#include "config.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

#include <rhash.h>
#if USE_READLINE
#include <readline/readline.h>
#include <readline/history.h>
#endif

int all_methods[RHASH_HASH_COUNT];
char* supported_methods_str = NULL;

static void init_rhash()
{
  rhash_library_init();
  size_t supported_methods_count = rhash_count();
  if (supported_methods_count != RHASH_HASH_COUNT)
  {
    fprintf(stderr, "Failed to init all hash methods");
    exit(1);
  }

  size_t len = 0;
  // Ignore all non-bit-mask hash ids for backward compatibility
  const int maxMethodCount = RHASH_HASH_COUNT > 31 ? 31 : RHASH_HASH_COUNT;
  int methodCount = 0;
  for (int i = 0; i < maxMethodCount; ++i)
  {
    all_methods[methodCount] = 1 << i;
    const char* maybeMethod = rhash_get_name(all_methods[methodCount]);
    if (maybeMethod == NULL)
      continue;

    methodCount++;
    len += sizeof((char)';') + strlen(maybeMethod);
  }

  supported_methods_str = malloc(len + sizeof((char)'\0'));
  if (supported_methods_str == NULL)
  {
    fprintf(stderr, "failed to remember all hash methods");
    exit(1);
  }

  char* ptr = supported_methods_str;
  for (int i = 0; i < methodCount; ++i)
  {
    const char* method = rhash_get_name(all_methods[i]);
    for (; *method != '\0'; method++)
      *ptr++ = tolower(*method);
    *ptr++ = ';';
  }
  *ptr = '\0';
}

static void close_rhash()
{
  free(supported_methods_str);
}

static void process(char* line)
{
  char* hashMethod = strtok(line, " \n");
  const char* fileOrLine = strtok(NULL, " \n");
  if (hashMethod == NULL)
    return;
  if (fileOrLine == NULL)
  {
    fprintf(stderr, "No second argument\n");
    return;
  }

  const char firstHashC = hashMethod[0];
  for (int i = 0; hashMethod[i]; ++i)
    hashMethod[i] = tolower(hashMethod[i]);
  const int base64 = firstHashC == hashMethod[0];

  const char* currMethod = strstr(supported_methods_str, hashMethod);
  const int correctStart =
    currMethod != NULL && (currMethod == supported_methods_str || *(currMethod - 1) == ';');
  if (!correctStart || currMethod[strlen(hashMethod)] != ';')
  {
    fprintf(stderr, "Unsupported hash method <%s>\n", hashMethod);
    return;
  }
  if (fileOrLine == NULL)
  {
    fprintf(stderr, "<%s> has no line/file argument\n", hashMethod);
    return;
  }

  int idx = 0;
  const char* ptr = supported_methods_str;
  while (ptr != currMethod)
    if (*ptr++ == ';')
      idx++;
  const int id = all_methods[idx];

  int res;
  unsigned char digest[64]; // should be enough, according to docs
  if (fileOrLine[0] == '"')
    res = rhash_msg(id, fileOrLine + 1, strlen(fileOrLine + 1), digest);
  else
    res = rhash_file(id, fileOrLine, digest);

  if (res < 0)
  {
    fprintf(stderr, "<%s> digest calc failed for <%s>\n", hashMethod, fileOrLine);
    return;
  }

  char msg[130];
  res =
    rhash_print_bytes(msg, digest, rhash_get_digest_size(id), (base64 ? RHPR_BASE64 : RHPR_HEX));
  if (res < 0)
  {
    fprintf(stderr, "failed to print bytes\n");
    return;
  }

  printf("%s\n", msg);
}

#if USE_READLINE
/* A static variable for holding the line. */
static char* line_read = (char*)NULL;

/* Read a string, and return a pointer to it.
   Returns NULL on EOF. */
static char* rl_gets(const char* prompt)
{
  /* If the buffer has already been allocated,
     return the memory to the free pool. */
  if (line_read)
  {
    free(line_read);
    line_read = (char*)NULL;
  }

  /* Get a line from the user. */
  line_read = readline(prompt);

  /* If the line has any text in it,
     save it on the history. */
  if (line_read && *line_read)
    add_history(line_read);

  return (line_read);
}

static void cli_loop(const char* prompt)
{
  char* line = NULL;
  for (;;)
  {
    line = rl_gets(prompt);
    if (line == NULL)
      return;
    process(line);
  }
}
#else
static void cli_loop(const char* prompt)
{
  ssize_t lineSize = -1;
  char* line = NULL;
  size_t lineCap = 0;
  for (;;)
  {
    printf("%s", prompt);
    fflush(stdout);
    lineSize = getline(&line, &lineCap, stdin);
    if (lineSize == -1)
      break;
    process(line);
  }
  if (prompt != NULL && prompt[0] != '\0')
    putchar('\n');
  free(line);
}
#endif

int main(int argc, const char** argv)
{
  init_rhash();

  if (argc == 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0))
  {
    printf(
      "rhasher: simple cli wrapper of rhash lib\n"
      "Supported methods: %s\n",
      supported_methods_str);
    close_rhash();
    return 0;
  }

  const char* prompt = isatty(STDIN_FILENO) ? "> " : "";
  cli_loop(prompt);

  close_rhash();
  return 0;
}
