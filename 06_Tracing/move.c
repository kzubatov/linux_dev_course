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
  OUTFILE_NOT_REG = 9,
  SAME_FILE = 10,
  INFILE_CLOSE = 1 << 4,
  OUTFILE_CLOSE = 1 << 5,
  INFILE_DELETE = 1 << 6,
  OUTFILE_DELETE = 1 << 7,
};

static int infile_fd = INVALID_FD;
static int outfile_fd = INVALID_FD;
static const char* file_to_delete = NULL;
static int delete_infile = 0;
static void do_exit(enum Error code)
{
  if (infile_fd != INVALID_FD)
    if (close(infile_fd) == FAILED_CLOSE)
    {
      perror("Failed to close infile");
      code |= INFILE_CLOSE;
    }
  if (outfile_fd != INVALID_FD)
    if (close(outfile_fd) == FAILED_CLOSE)
    {
      perror("Failed to close outfile");
      code |= OUTFILE_CLOSE;
    }
  if (file_to_delete != NULL)
    if (unlink(file_to_delete) == FAILED_UNLINK)
    {
      perror(delete_infile ? "Failed to remove infile" : "Failed to remove outfile");
      code |= delete_infile ? INFILE_DELETE : OUTFILE_DELETE;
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

  const char* infile = argv[INFILE_ARG_NO];
  const char* outfile = argv[OUTFILE_ARG_NO];

  infile_fd = open(infile, O_RDONLY);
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
  if (stat(outfile, &outfileStat) == STAT_ERROR)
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
    fprintf(stderr, "outfile is no a regular file\n");
    do_exit(OUTFILE_NOT_REG);
  }
  else if (infileStat.st_dev == outfileStat.st_dev && infileStat.st_ino == outfileStat.st_ino)
  {
    fprintf(stderr, "infile and outfile are same\n");
    do_exit(SAME_FILE);
  }

  // If outfile is created, create it with same mode
  int infileMode = infileStat.st_mode & 0777;
  mode_t oldUmask = umask(0);
  outfile_fd = creat(outfile, infileMode);
  umask(oldUmask);

  if (outfile_fd == INVALID_FD)
  {
    perror("Failed to open outfile");
    do_exit(OUTFILE_OPEN);
  }
  file_to_delete = outfile;

  unsigned char tmp[TMP_BUF_SIZE];
  int count = 0;
  while ((count = read(infile_fd, tmp, TMP_BUF_SIZE)) != 0)
  {
    if (count == FAILED_READ)
    {
      perror("Failed to read from infile");
      do_exit(INFILE_READ);
    }
    if (write(outfile_fd, tmp, count) == FAILED_WRITE)
    {
      perror("Failed to write to outfile");
      do_exit(OUTFILE_WRITE);
    }
  }
  delete_infile = 1;
  file_to_delete = infile;

  do_exit(SUCCESS);
}
