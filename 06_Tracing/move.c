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
};

static int infile_fd = INVALID_FD;
static int outfile_fd = INVALID_FD;
static const char* file_to_delete = NULL;
static void do_exit(int code)
{
  if (infile_fd != INVALID_FD)
    close(infile_fd);
  if (outfile_fd != INVALID_FD)
    close(outfile_fd);
  if (file_to_delete != NULL)
    unlink(file_to_delete);
  _exit(code);
}

int main(int argc, char* argv[])
{
  if (argc != NUM_ARGS)
  {
    print_help();
    return 1;
  }

  const char* infile = argv[INFILE_ARG_NO];
  const char* outfile = argv[OUTFILE_ARG_NO];

  infile_fd = open(infile, O_RDONLY);
  if (infile_fd == INVALID_FD)
  {
    perror("Failed to open infile");
    do_exit(1);
  }
  struct stat infileStat;
  if (fstat(infile_fd, &infileStat) == STAT_ERROR)
  {
    perror("Failed to read infile info");
    do_exit(1);
  }
  else if (!S_ISREG(infileStat.st_mode))
  {
    fprintf(stderr, "infile is not a regular file\n");
    do_exit(1);
  }

  struct stat outfileStat;
  if (stat(outfile, &outfileStat) == STAT_ERROR)
  {
    if (errno != ENOENT)
    {
      perror("Failed to get stat of outfile");
      do_exit(1);
    }
    // otherwise, file doesn't exist and we will create it
  }
  else if (infileStat.st_dev == outfileStat.st_dev && infileStat.st_ino == outfileStat.st_ino)
  {
    fprintf(stderr, "infile and outfile are same\n");
    do_exit(1);
  }

  // If outfile is created, create it with same mode
  int infileMode = infileStat.st_mode & 0777;
  mode_t oldUmask = umask(0);
  outfile_fd = creat(outfile, infileMode);
  umask(oldUmask);

  if (outfile_fd == INVALID_FD)
  {
    perror("Failed to open outfile");
    do_exit(1);
  }
  file_to_delete = outfile;

  unsigned char tmp[TMP_BUF_SIZE];
  int count = 0;
  while ((count = read(infile_fd, tmp, TMP_BUF_SIZE)) != 0)
  {
    if (count == FAILED_READ)
    {
      perror("Failed to read from infile");
      do_exit(1);
    }
    if (write(outfile_fd, tmp, count) == FAILED_WRITE)
    {
      perror("Failed to write to outfile");
      do_exit(1);
    }
  }
  file_to_delete = infile;

  do_exit(0);
}
