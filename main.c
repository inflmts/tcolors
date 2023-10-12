/*
 * tcolors - terminal rainbow maker
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static const char *usage = "\
usage: tcolors [<option>...]\n\
options:\n\
  -t <table>    select table: 8 (default), 256\n\
  -h            show this help\n\
";

void ansi_row()
{
  printf("\e[0m\n");
}

/* Draw an 8-color table */
void table8()
{
  printf("      ");
  for (int bg = '0'; bg <= '7'; bg++) {
    printf("  4%cm  ", bg);
  }
  printf("\n");
  for (int fg = '0'; fg <= '7'; fg++) {
    printf("  3%cm \e[3%cm", fg, fg);
    for (int bg = '0'; bg <= '7'; bg++) {
      printf("\e[4%cm color ", bg);
    }
    printf("\e[0m\n1;3%cm \e[1;3%cm", fg, fg);
    for (int bg = '0'; bg <= '7'; bg++) {
      printf("\e[4%cm color ", bg);
    }
    printf("\e[0m\n");
  }
}

/* Draw a 256-color table */
void table256()
{
  for (int i = 0; i < 32; i++) {
    for (int j = 0; j < 8; j++) {
      int idx = i + j * 32;
      printf(" \e[48;5;%dm   \e[0m %-3d", idx, idx);
    }
    printf("\n");
  }
}

int main(int argc, char **argv)
{
  int opt;
  void (*table)(void) = table8;

  while ((opt = getopt(argc, argv, "t:h")) != -1) {
    switch (opt) {
      case 't':
        if (!strcmp(optarg, "8")) {
          table = table8;
        } else if (!strcmp(optarg, "256")) {
          table = table256;
        } else {
          fprintf(stderr, "error: invalid table '%s'\n", optarg);
          fprintf(stderr, "Valid table values are 8, 256\n");
          exit(1);
        }
        break;
      case 'h':
        fputs(usage, stdout);
        exit(0);
      default:
        exit(1);
    }
  }

  table();
  return 0;
}

