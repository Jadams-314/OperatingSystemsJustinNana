/* shell.c - Nana and Justin - Project D */

int getWord(char*, int, char*);

int main()
{
  char line[80];
  char name[7];
  char name2[7];
  char num[5];
  char dirbuf[512];
  char buffer[13312];
  int sectorsRead;
  int entry;
  int i;
  int n;
  int tens;
  int total;
  int sectors;

  while (1)
  {
    syscall(0, "SHELL> ", 0, 0);
    syscall(1, line, 0, 0);

    if (line[0] == 't' && line[1] == 'y' && line[2] == 'p' && line[3] == 'e' && line[4] == ' ')
    {
      getWord(line, 5, name);
      syscall(3, name, buffer, &sectorsRead);
      if (sectorsRead > 0)
      {
        syscall(0, buffer, 0, 0);
        syscall(0, "\r\n", 0, 0);
      }
      else
      {
        syscall(0, "File not found\r\n", 0, 0);
      }
    }
    else if (line[0] == 'e' && line[1] == 'x' && line[2] == 'e' && line[3] == 'c' && line[4] == ' ')
    {
      getWord(line, 5, name);
      syscall(3, name, buffer, &sectorsRead);
      if (sectorsRead > 0)
      {
        syscall(4, name, 0, 0);
      }
      else
      {
        syscall(0, "Program not found\r\n", 0, 0);
      }
    }
    else if (line[0] == 'd' && line[1] == 'i' && line[2] == 'r' && line[3] <= ' ')
    {
      syscall(2, dirbuf, 2, 0);
      for (entry = 0; entry < 512; entry = entry + 32)
      {
        if (dirbuf[entry] != 0)
        {
          for (i = 0; i < 6; i = i + 1)
          {
            if (dirbuf[entry + i] == 0)
            {
              break;
            }
            name[i] = dirbuf[entry + i];
          }
          name[i] = '\0';

          n = 0;
          for (i = 6; i < 32; i = i + 1)
          {
            if (dirbuf[entry + i] != 0)
            {
              n = n + 1;
            }
          }
          tens = 0;
          while (n >= 10)
          {
            n = n - 10;
            tens = tens + 1;
          }
          if (tens == 0)
          {
            num[0] = ' ';
          }
          else
          {
            num[0] = '0' + tens;
          }
          num[1] = '0' + n;
          num[2] = '\r';
          num[3] = '\n';
          num[4] = '\0';

          syscall(0, name, 0, 0);
          syscall(0, "  ", 0, 0);
          syscall(0, num, 0, 0);
        }
      }
    }
    else if (line[0] == 'd' && line[1] == 'e' && line[2] == 'l' && line[3] == ' ')
    {
      getWord(line, 4, name);
      syscall(7, name, 0, 0);
    }
    else if (line[0] == 'c' && line[1] == 'o' && line[2] == 'p' && line[3] == 'y' && line[4] == ' ')
    {
      i = getWord(line, 5, name);
      getWord(line, i, name2);
      if (name[0] == '\0' || name2[0] == '\0')
      {
        syscall(0, "Usage: copy file1 file2\r\n", 0, 0);
      }
      else
      {
        syscall(3, name, buffer, &sectorsRead);
        if (sectorsRead == 0)
        {
          syscall(0, "File not found\r\n", 0, 0);
        }
        else
        {
          syscall(8, buffer, name2, sectorsRead);
        }
      }
    }
    else if (line[0] == 'c' && line[1] == 'o' && line[2] == 'p' && line[3] == 'y' && line[4] == ' ')
    {
      i = getWord(line, 5, name);
      getWord(line, i, name2);
      if (name[0] == '\0' || name2[0] == '\0')
      {
        syscall(0, "Usage: copy file1 file2\r\n", 0, 0);
      }
      else
      {
        syscall(3, name, buffer, &sectorsRead);
        if (sectorsRead == 0)
        {
          syscall(0, "File not found\r\n", 0, 0);
        }
        else
        {
          syscall(8, buffer, name2, sectorsRead);
        }
      }
    }
    else if (line[0] == 'c' && line[1] == 'r' && line[2] == 'e' && line[3] == 'a' && line[4] == 't' && line[5] == 'e' && line[6] == ' ')
    {
      getWord(line, 7, name);
      if (name[0] == '\0')
      {
        syscall(0, "Usage: create filename\r\n", 0, 0);
      }
      else
      {
        total = 0;
        while (total < 13000)
        {
          syscall(0, "> ", 0, 0);
          syscall(1, line, 0, 0);
          if (line[0] == 0xa)
          {
            break;
          }
          i = 0;
          while (line[i] != 0xa)
          {
            buffer[total] = line[i];
            total = total + 1;
            i = i + 1;
          }
          buffer[total] = 0xd;
          buffer[total + 1] = 0xa;
          total = total + 2;
        }
        buffer[total] = '\0';
        total = total + 1;
        sectors = 0;
        while (total > 0)
        {
          total = total - 512;
          sectors = sectors + 1;
        }
        syscall(8, buffer, name, sectors);
      }
    }
    else
    {
      syscall(0, "Bad Command!\r\n", 0, 0);
    }
  }
  return 0;
}

/* copies the next word of line (starting at start) into word, max 6 letters.
   returns the position just after the word */
int getWord(char* line, int start, char* word)
{
  int i = 0;

  while (line[start] == ' ')
  {
    start = start + 1;
  }
  while (line[start] > ' ')
  {
    if (i < 6)
    {
      word[i] = line[start];
      i = i + 1;
    }
    start = start + 1;
  }
  word[i] = '\0';
  return start;
}
