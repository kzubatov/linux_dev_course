#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>

static void print_help()
{
  fprintf(stderr, "Usage: move infile outfile\n");
}

enum
{
  INFILE_ARG_NO = 1,
  OUTFILE_ARG_NO = 2,
  NUM_ARGS = 3,
  TMP_BUF_SIZE = 4096,
  INVALID_FD = -1,
  STAT_ERROR = -1,
  FAILED_READ = -1,
  FAILED_WRITE = -1,
  FAILED_CLOSE = -1,
  FAILED_UNLINK = -1,
  MAX_WRITE_READ_ATTEMPTS = 10,
};

enum Error
{
  SUCCESS = 0,
  USAGE = 1,
  INFILE_OPEN = 2,
  INFILE_STAT = 3,
  INFILE_NOT_REG = 4,
  INFILE_READ = 5,
  OUTFILE_OPEN = 6,
  OUTFILE_STAT = 7,
  OUTFILE_WRITE = 8,
  OUTFILE_WRITE_EMPTY = 9,
  OUTFILE_NOT_REG = 10,
  SAME_FILE = 11,
  INFILE_CLOSE = 1 << 4,
  OUTFILE_CLOSE = 1 << 5,
  INFILE_DELETE = 1 << 6,
  OUTFILE_DELETE = 1 << 7,
};

static int infile_fd = INVALID_FD;
static int outfile_fd = INVALID_FD;
static const char* infile = NULL;
static const char* outfile = NULL;

static enum Delete
{
  Nothing,
  Input,
  Output,
} delete_target = Nothing;

static void do_exit(enum Error code)
{
  if (infile_fd != INVALID_FD)
    if (close(infile_fd) == FAILED_CLOSE)
    {
      perror("Failed to close infile");
      code |= INFILE_CLOSE;
      delete_target = delete_target == Nothing ? Nothing : Output;
    }
  if (outfile_fd != INVALID_FD)
    if (close(outfile_fd) == FAILED_CLOSE)
    {
      perror("Failed to close outfile");
      code |= OUTFILE_CLOSE;
      delete_target = delete_target == Nothing ? Nothing : Output;
    }
  if (delete_target != Nothing)
    if (unlink(delete_target == Input ? infile : outfile) == FAILED_UNLINK)
    {
      perror(delete_target == Input ? "Failed to remove infile" : "Failed to remove outfile");
      code |= delete_target == Input ? INFILE_DELETE : OUTFILE_DELETE;
    }
  _exit(code);
}

int main(int argc, char* argv[])
{
  if (argc != NUM_ARGS)
  {
    print_help();
    do_exit(USAGE);
  }

  infile = argv[INFILE_ARG_NO];
  outfile = argv[OUTFILE_ARG_NO];

  // only ro regular files are expected
  infile_fd = open(infile, O_RDONLY | O_NONBLOCK | O_NOFOLLOW);
  if (infile_fd == INVALID_FD)
  {
    perror("Failed to open infile");
    do_exit(INFILE_OPEN);
  }
  struct stat infileStat;
  if (fstat(infile_fd, &infileStat) == STAT_ERROR)
  {
    perror("Failed to read infile info");
    do_exit(INFILE_STAT);
  }
  else if (!S_ISREG(infileStat.st_mode))
  {
    fprintf(stderr, "infile is not a regular file\n");
    do_exit(INFILE_NOT_REG);
  }

  struct stat outfileStat;
  // symlink are not supported (and not required:))
  if (lstat(outfile, &outfileStat) == STAT_ERROR)
  {
    if (errno != ENOENT)
    {
      perror("Failed to get stat of outfile");
      do_exit(OUTFILE_STAT);
    }
    // otherwise, file doesn't exist and we will create it
  }
  else if (!S_ISREG(outfileStat.st_mode))
  {
    fprintf(stderr, "outfile is not a regular file\n");
    do_exit(OUTFILE_NOT_REG);
  }
  else if (infileStat.st_dev == outfileStat.st_dev && infileStat.st_ino == outfileStat.st_ino)
  {
    fprintf(stderr, "infile and outfile are same\n");
    do_exit(SAME_FILE);
  }

  // If outfile is created, create it with same mode
  mode_t infileMode = infileStat.st_mode & 0777;
  mode_t oldUmask = umask(0);
  outfile_fd = open(outfile, O_TRUNC | O_CREAT | O_WRONLY, infileMode);
  int openErrno = errno;
  umask(oldUmask);

  if (outfile_fd == INVALID_FD)
  {
    errno = openErrno;
    perror("Failed to open outfile");
    do_exit(OUTFILE_OPEN);
  }
  delete_target = Output;

  unsigned char tmp[TMP_BUF_SIZE];
  ssize_t readCount = 0;
  int readAttempt = 0;
  while ((readCount = read(infile_fd, tmp, TMP_BUF_SIZE)) != 0)
  {
    readAttempt++;
    if (readCount == FAILED_READ)
    {
      // try again
      if (readAttempt < MAX_WRITE_READ_ATTEMPTS && errno == EINTR)
        continue;
      perror("Failed to read from infile");
      do_exit(INFILE_READ);
    }
    ssize_t writeCount = 0;
    int writeAttempts = 0;
    while (writeCount < readCount)
    {
      ssize_t writeCountTmp = write(outfile_fd, tmp + writeCount, readCount - writeCount);
      writeAttempts++;
      if (writeCountTmp <= 0)
      {
        if (writeCountTmp == FAILED_WRITE)
        {
          if (writeAttempts < MAX_WRITE_READ_ATTEMPTS && errno == EINTR)
            continue;

          perror("Failed to write to outfile");
          do_exit(OUTFILE_WRITE);
        }

        fprintf(stderr, "Failed to write to outfile, 0 was written\n");
        do_exit(OUTFILE_WRITE_EMPTY);
      }
      writeAttempts = 0;
      writeCount += writeCountTmp;
    }
    readAttempt = 0;
  }

  delete_target = Input;

  do_exit(SUCCESS);
}
