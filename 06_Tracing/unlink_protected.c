#include <dlfcn.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

int unlink(const char* pathname)
{
  const char* filename = strrchr(pathname, '/');
  filename = filename ? filename + 1 : pathname;

  if (strstr(filename, "PROTECT") != NULL)
  {
    errno = EPERM;
    return -1;
  }

  int (*real_unlink)(const char*) = dlsym(RTLD_NEXT, "unlink");

  if (real_unlink == NULL)
  {
    errno = ENOSYS;
    return -1;
  }

  return real_unlink(pathname);
}
