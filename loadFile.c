/* loadFile.c - Margaret Black, 2007, modified 2019 - loads a file into the file system */
#include <stdio.h>

int main(int argc, char* argv[])
{
  int i;
  if (argc < 2)
  {
    printf("Specify file name to load\n");
    return 0;
  }

  FILE* loadFil;
  loadFil = fopen(argv[1], "r");
  if (loadFil == 0)
  {
    printf("File not found\n");
    return 0;
  }

  FILE* floppy;
  floppy = fopen("diskc.img", "r+");
  if (floppy == 0)
  {
    printf("diskc.img not found\n");
    return 0;
  }

  char map[512];
  fseek(floppy, 512, SEEK_SET);
  for (i = 0; i < 512; i++)
    map[i] = fgetc(floppy);

  char dir[512];
  fseek(floppy, 512 * 2, SEEK_SET);
  for (i = 0; i < 512; i++)
    dir[i] = fgetc(floppy);

  for (i = 0; i < 512; i = i + 0x20)
    if (dir[i] == 0)
      break;
  if (i == 512)
  {
    printf("Not enough room in directory\n");
    return 0;
  }
  int dirindex = i;

  for (i = 0; i < 6; i++)
    dir[dirindex + i] = 0x00;
  for (i = 0; i < 6; i++)
  {
    if (argv[1][i] == 0)
      break;
    dir[dirindex + i] = argv[1][i];
  }
  dirindex = dirindex + 6;

  int sectcount = 0;
  while (!feof(loadFil))
  {
    if (sectcount == 26)
    {
      printf("Not enough space in directory entry for file\n");
      return 0;
    }
    for (i = 3; i < 256; i++)
      if (map[i] == 0)
        break;
    if (i == 256)
    {
      printf("Not enough room for file\n");
      return 0;
    }
    map[i] = 0xFF;
    dir[dirindex] = i;
    dirindex++;
    sectcount++;
    fseek(floppy, i * 512, SEEK_SET);
    for (i = 0; i < 512; i++)
    {
      if (feof(loadFil))
      {
        fputc(0x0, floppy);
        break;
      }
      else
      {
        char c = fgetc(loadFil);
        fputc(c, floppy);
      }
    }
  }

  fseek(floppy, 512, SEEK_SET);
  for (i = 0; i < 512; i++)
    fputc(map[i], floppy);
  fseek(floppy, 512 * 2, SEEK_SET);
  for (i = 0; i < 512; i++)
    fputc(dir[i], floppy);
  fclose(floppy);
  fclose(loadFil);
  return 0;
}
