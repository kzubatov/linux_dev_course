#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>

enum
{
  LEFT,
  RIGHT,
  UP,
  DOWN,
  TOTAL,
};

static void dfs(int* visited, int* has_corridor, int size, int x, int y)
{
  visited[y * size + x] = 1;

  int randomDirection = rand() % TOTAL;
  const int base = y * (2 * size - 1) + x;

  for (int i = 0; i < TOTAL; ++i)
  {
    int xOffset = 0, yOffset = 0;
    int wallIndex = base;

    switch (randomDirection)
    {
    case LEFT:
      xOffset = -1;
      wallIndex -= 1;
      break;
    case RIGHT:
      xOffset = 1;
      break;
    case DOWN:
      yOffset = 1;
      wallIndex += size - 1;
      break;
    case UP:
      yOffset = -1;
      wallIndex -= size;
      break;
    }

    const int nx = x + xOffset;
    const int ny = y + yOffset;

    if (nx >= 0 && nx < size && ny >= 0 && ny < size && !visited[ny * size + nx])
    {
      has_corridor[wallIndex] = 1;
      dfs(visited, has_corridor, size, nx, ny);
    }

    randomDirection = (randomDirection + 1) % TOTAL;
  }
}

static void print_wall(int size, char wall)
{
  for (int i = 0; i < 2 * size + 1; ++i)
    putchar(wall);
  putchar('\n');
}

static void print_horizontal_line(int** has_corridor, char corridor, char wall, int size)
{
  putchar(wall);
  putchar(corridor);
  for (int i = 0; i < size - 1; ++i)
  {
    putchar(*(*has_corridor)++ ? corridor : wall);
    putchar(corridor);
  }
  putchar(wall);
  putchar('\n');
}


int main(int argc, char** argv)
{
  char wall = '#';
  char corridor = '.';
  int size = 6;

  if (argc != 4)
  {
    fprintf(stderr, "Usage: %s seed symbols size\n", argv[0]);
    return 1;
  }

  char* end;
  errno = 0;
  unsigned long parsedSeed = strtoul(argv[1], &end, 10);
  if (errno || end == argv[1] || *end || argv[1][0] == '-' || parsedSeed > UINT_MAX)
  {
    fprintf(stderr, "Invalid seed\n");
    return 1;
  }

  if (!argv[2][0] || !argv[2][1] || argv[2][2] || argv[2][0] == argv[2][1])
  {
    fprintf(stderr, "Invalid lab symbols\n");
    return 1;
  }

  corridor = argv[2][0];
  wall = argv[2][1];

  size = strtol(argv[3], &end, 10);
  const int limit = 580; // stack overflow on 581
  if (end == argv[3] || *end || size < 1 || size > limit)
  {
    fprintf(stderr, "Invalid lab size, limit is %d\n", limit);
    return 1;
  }

  srand((unsigned)parsedSeed);

  int* visited = calloc(size * size + 2 * (size - 1) * size, sizeof(*visited));
  if (!visited)
  {
    perror("calloc");
    return 1;
  }

  int* hasCorridor = visited + size * size;
  dfs(visited, hasCorridor, size, rand() % size, rand() % size);

  print_wall(size, wall);
  for (int i = 0; i < size - 1; ++i)
  {
    print_horizontal_line(&hasCorridor, corridor, wall, size);
    putchar(wall);
    for (int j = 0; j < size; ++j)
    {
      putchar(*hasCorridor++ ? corridor : wall);
      putchar(wall);
    }
    putchar('\n');
  }
  print_horizontal_line(&hasCorridor, corridor, wall, size);
  print_wall(size, wall);
  free(visited);
  return 0;
}
