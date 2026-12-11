#include "config.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <locale.h>
#include <libintl.h>

#define _(str) gettext((str))


static void print_help(FILE* out, int exit_code)
{
  fprintf(
    out,
    _("numguesser: [start=1] [end=100]\n"
      "A simple game that guesses your number. Answer with yes or no.\n"));
  exit(exit_code);
}

static int read_answer(void)
{
  char answer[256];

  if (fgets(answer, sizeof(answer), stdin) == NULL)
  {
    fprintf(stderr, _("Input ended. YOU LOSE! Goodbye!\n"));
    exit(1);
  }
  char* end = strchr(answer, '\n');
  if (end != NULL)
    *end = '\0';
  else if (!feof(stdin))
  {
    printf(_("You're trying to hack me! I don't want to play with you anymore >:(\n"));
    exit(1);
  }

  if (strcmp(answer, _("yes")) == 0)
    return 1;

  if (strcmp(answer, _("no")) == 0)
    return 0;

  printf(_("wrong input, try again\n"));
  return -1;
}

int main(int argc, char** argv)
{
  long start = 1;
  long end = 100;

  setlocale(LC_ALL, "");
  bindtextdomain(PACKAGE, LOCALEDIR);
  textdomain(PACKAGE);

  if (argc == 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0))
  {
    print_help(stdout, 0);
  }
  else if (argc == 3)
  {
    errno = 0;
    char* endptr = NULL;
    start = strtol(argv[1], &endptr, 10);
    if (errno != 0 || endptr == argv[1] || *endptr != '\0')
    {
      fprintf(stderr, _("wrong start number\n"));
      exit(1);
    }

    errno = 0;
    end = strtol(argv[2], &endptr, 10);
    if (errno != 0 || endptr == argv[2] || *endptr != '\0')
    {
      fprintf(stderr, _("wrong end number\n"));
      exit(1);
    }

    if (end < start)
    {
      fprintf(stderr, _("your range [%ld, %ld] is invalid, have a nice day\n"), start, end);
      exit(1);
    }
  }
  else if (argc != 1)
  {
    print_help(stderr, 1);
  }

  printf(_("Think of a number in the range [%ld, %ld]\n"), start, end);

  while (start < end)
  {
    const long guess = start + (long)(((unsigned long)end - (unsigned long)start) / 2);
    printf(_("Is your number greater than %ld?\n"), guess);
    const int answer = read_answer();
    if (answer == -1)
      continue;

    if (answer == 1)
      start = guess + 1;
    else
      end = guess;
  }

  while (1)
  {
    printf(_("Is your number %ld?\n"), start);
    const int answer = read_answer();
    if (answer == -1)
      continue;

    if (answer == 0)
    {
      printf(_("I give up, you're a liar!\n"));
      exit(1);
    }

    printf(_("Great! Hope you had fun. See you later!\n"));
    break;
  }

  return 0;
}
