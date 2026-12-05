#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>

void print_help()
{
  fprintf(stderr, "Usage: move infile outfile\n");
}

enum
{
  TMP_BUF_SIZE = 4096,
};

int main(int argc, char* argv[])
{
  if (argc != 3)
  {
    print_help();
    return 1;
  }

  const char* infile = argv[1];
  const char* outfile = argv[2];

  int infileFd = open(infile, O_RDONLY);
  if (infileFd == -1)
  {
    perror("Failed to open infile");
  }
  struct stat infileStat;
  if (fstat(infileFd, &infileStat) == -1)
  {
    perror("Failed to read infile info");
  }
  else if (!S_ISREG(infileStat.st_mode))
  {
    fprintf(stderr, "infile is not a regular file\n");
  }

  struct stat outfileStat;
  if (stat(outfile, &outfileStat) == -1)
  {
    if (errno != ENOENT)
    {
      perror("Failed to get stat of outfile");
    }
  }
  else if (infileStat.st_dev == outfileStat.st_dev && infileStat.st_ino == outfileStat.st_ino)
  {
    fprintf(stderr, "infile and outfile are same\n");
    return 1;
  }

  int infileMode = infileStat.st_mode & 0777;
  mode_t oldUmask = umask(0);
  int outfileFd = creat(outfile, infileMode);
  umask(oldUmask);
  if (outfileFd == -1)
  {
    perror("Failed to open outfile");
  }

  unsigned char tmp[TMP_BUF_SIZE];
  int count = 0;
  while ((count = read(infileFd, tmp, TMP_BUF_SIZE)) != 0)
  {
    if (count == -1)
    {
      perror("Failed to read from infile");
      return 1;
    }
    if (write(outfileFd, tmp, count) == -1)
    {
      perror("Failed to write to outfile");
      return 1;
    }
  }
  return 0;
}
