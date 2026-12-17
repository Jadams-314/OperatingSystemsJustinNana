/* kernel.c - Nana and Justin - Project E */

void printString(char*);
void readString(char*);
void readSector(char*, int);
void writeSector(char*, int);
void readFile(char*, char*, int*);
void deleteFile(char*);
void writeFile(char*, char*, int);
void executeProgram(char*);
void terminate();
void handleInterrupt21(int, int, int, int);
void handleTimerInterrupt(int, int);
void returnFromTimer(int, int);
void makeTimerInterrupt();
void killProcess(int);
void wakeWaiters(int);
void executeAndWait(char*);
void initializeProgram(int);
int setKernelDataSegment();
void restoreDataSegment(int);

int processActive[8];
int processStackPointer[8];
int currentProcess;
int processWaitingOn[8];
int lastStarted;

int main()
{
  int i;

  makeInterrupt21();

  for (i = 0; i < 8; i = i + 1)
  {
    processActive[i] = 0;
    processStackPointer[i] = 0xff00;
  }
  currentProcess = -1;

  interrupt(0x21, 4, "shell", 0, 0);
  makeTimerInterrupt();

  while (1) {}
  return 0;
}

void printString(char* chars)
{
  int i = 0;
  while (chars[i] != '\0')
  {
    interrupt(0x10, 0xe * 256 + chars[i], 0, 0, 0);
    i = i + 1;
  }
}

void readString(char* line)
{
  int i = 0;
  int c;

  while (1)
  {
    c = interrupt(0x16, 0, 0, 0, 0);

    if (c == 0xd)
    {
      line[i] = 0xa;
      line[i + 1] = 0x0;
      interrupt(0x10, 0xe * 256 + 0xd, 0, 0, 0);
      interrupt(0x10, 0xe * 256 + 0xa, 0, 0, 0);
      return;
    }
    else if (c == 0x8 || c == 0x7f)
    {
      if (i > 0)
      {
        i = i - 1;
        interrupt(0x10, 0xe * 256 + 0x8, 0, 0, 0);
        interrupt(0x10, 0xe * 256 + ' ', 0, 0, 0);
        interrupt(0x10, 0xe * 256 + 0x8, 0, 0, 0);
      }
    }
    else
    {
      line[i] = c;
      i = i + 1;
      interrupt(0x10, 0xe * 256 + c, 0, 0, 0);
    }
  }
}

void readSector(char* buffer, int sector)
{
  int relsector = sector + 1;
  int track = 0;
  int head = 0;

  interrupt(0x13, 2 * 256 + 1, buffer, track * 256 + relsector, head * 256 + 0x80);
}

void writeSector(char* buffer, int sector)
{
  int relsector = sector + 1;
  int track = 0;
  int head = 0;

  interrupt(0x13, 3 * 256 + 1, buffer, track * 256 + relsector, head * 256 + 0x80);
}

void readFile(char* filename, char* buffer, int* sectorsRead)
{
  char dir[512];
  int fileentry;
  int i;
  int match;
  int s;

  *sectorsRead = 0;
  readSector(dir, 2);

  for (fileentry = 0; fileentry < 512; fileentry = fileentry + 32)
  {
    match = 1;
    for (i = 0; i < 6; i = i + 1)
    {
      if (filename[i] != dir[fileentry + i])
      {
        match = 0;
        break;
      }
      if (filename[i] == '\0')
        break;
    }

    if (match == 1)
    {
      s = 6;
      while (s < 32 && dir[fileentry + s] != 0)
      {
        readSector(buffer, dir[fileentry + s]);
        buffer = buffer + 512;
        *sectorsRead = *sectorsRead + 1;
        s = s + 1;
      }
      return;
    }
  }
}

void deleteFile(char* filename)
{
  char map[512];
  char dir[512];
  int fileentry;
  int i;
  int match;
  int s;
  int sector;

  if (filename[0] == '\0')
  {
    return;
  }

  readSector(map, 1);
  readSector(dir, 2);

  for (fileentry = 0; fileentry < 512; fileentry = fileentry + 32)
  {
    match = 1;
    for (i = 0; i < 6; i = i + 1)
    {
      if (filename[i] != dir[fileentry + i])
      {
        match = 0;
        break;
      }
      if (filename[i] == '\0')
        break;
    }

    if (match == 1)
    {
      dir[fileentry] = '\0';

      for (s = 6; s < 32; s = s + 1)
      {
        sector = dir[fileentry + s] & 0xff;
        if (sector == 0)
        {
          break;
        }
        map[sector] = 0;
      }

      writeSector(map, 1);
      writeSector(dir, 2);
      return;
    }
  }
}

void writeFile(char* buffer, char* filename, int numberOfSectors)
{
  char map[512];
  char dir[512];
  int fileentry;
  int i;
  int s;
  int sector;
  int found;

  if (numberOfSectors > 26)
  {
    return;
  }

  readSector(map, 1);
  readSector(dir, 2);

  found = 0;
  for (fileentry = 0; fileentry < 512; fileentry = fileentry + 32)
  {
    if (dir[fileentry] == '\0')
    {
      found = 1;
      break;
    }
  }
  if (found == 0)
  {
    return;
  }

  for (i = 0; i < 6; i = i + 1)
  {
    dir[fileentry + i] = '\0';
  }
  for (i = 0; i < 6; i = i + 1)
  {
    if (filename[i] == '\0')
    {
      break;
    }
    dir[fileentry + i] = filename[i];
  }

  for (s = 0; s < numberOfSectors; s = s + 1)
  {
    for (sector = 3; sector < 256; sector = sector + 1)
    {
      if (map[sector] == 0)
      {
        break;
      }
    }
    if (sector == 256)
    {
      return;
    }

    map[sector] = 0xff;
    dir[fileentry + 6 + s] = sector;
    writeSector(buffer, sector);
    buffer = buffer + 512;
  }

  for (s = numberOfSectors; s < 26; s = s + 1)
  {
    dir[fileentry + 6 + s] = 0;
  }

  writeSector(map, 1);
  writeSector(dir, 2);
}

void executeProgram(char* name)
{
  char buffer[13312];
  int sectorsRead;
  int i;
  int entry;
  int segment;
  int dataseg;

  readFile(name, buffer, &sectorsRead);

  if (sectorsRead == 0)
  {
    dataseg = setKernelDataSegment();
    printString("Program not found\r\n");
    restoreDataSegment(dataseg);
    return;
  }

  dataseg = setKernelDataSegment();
  entry = -1;
  for (i = 0; i < 8; i = i + 1)
  {
    if (processActive[i] == 0)
    {
      entry = i;
      break;
    }
  }
  restoreDataSegment(dataseg);

  if (entry == -1)
  {
    dataseg = setKernelDataSegment();
    printString("No free process slots\r\n");
    restoreDataSegment(dataseg);
    return;
  }

  segment = (entry + 2) * 0x1000;

  for (i = 0; i < sectorsRead * 512; i = i + 1)
  {
    putInMemory(segment, i, buffer[i]);
  }

  initializeProgram(segment);

  dataseg = setKernelDataSegment();
  processActive[entry] = 1;
  lastStarted = entry;
  processStackPointer[entry] = 0xff00;
  restoreDataSegment(dataseg);
}

void terminate()
{
  int dataseg;

  dataseg = setKernelDataSegment();
  wakeWaiters(currentProcess);
  processActive[currentProcess] = 0;
  restoreDataSegment(dataseg);

  while (1) {}
}

void handleInterrupt21(int ax, int bx, int cx, int dx)
{
  if (ax == 10)
  {
    executeAndWait(bx);
  }
  else if (ax == 9)
  {
    killProcess(bx);
  }
  else if (ax == 0)
  {
    printString((char*) bx);
  }
  else if (ax == 1)
  {
    readString((char*) bx);
  }
  else if (ax == 2)
  {
    readSector((char*) bx, cx);
  }
  else if (ax == 3)
  {
    readFile((char*) bx, (char*) cx, (int*) dx);
  }
  else if (ax == 4)
  {
    executeProgram((char*) bx);
  }
  else if (ax == 5)
  {
    terminate();
  }
  else if (ax == 6)
  {
    writeSector((char*) bx, cx);
  }
  else if (ax == 7)
  {
    deleteFile((char*) bx);
  }
  else if (ax == 8)
  {
    writeFile((char*) bx, (char*) cx, dx);
  }
  else
  {
    printString("Error: invalid interrupt 21 service number");
  }
}

void handleTimerInterrupt(int segment, int sp)
{
  int dataseg;

  dataseg = setKernelDataSegment();

  if (currentProcess != -1)
  {
    processStackPointer[currentProcess] = sp;
  }

  while (1)
  {
    currentProcess = currentProcess + 1;
    if (currentProcess == 8)
    {
      currentProcess = 0;
    }
    if (processActive[currentProcess] == 1)
    {
      break;
    }
  }

  segment = (currentProcess + 2) * 0x1000;
  sp = processStackPointer[currentProcess];

  restoreDataSegment(dataseg);
  returnFromTimer(segment, sp);
}

void killProcess(int process)
{
  int dataseg;

  if (process < 1 || process > 7)
  {
    return;
  }
  dataseg = setKernelDataSegment();
  wakeWaiters(process);
  processActive[process] = 0;
  restoreDataSegment(dataseg);
}

void wakeWaiters(int p)
{
  int i;

  for (i = 0; i < 8; i = i + 1)
  {
    if (processActive[i] == 2 && processWaitingOn[i] == p)
    {
      processActive[i] = 1;
    }
  }
}

void executeAndWait(char* name)
{
  int dataseg;
  int child;
  int state;

  dataseg = setKernelDataSegment();
  lastStarted = -1;
  restoreDataSegment(dataseg);

  executeProgram(name);

  dataseg = setKernelDataSegment();
  child = lastStarted;
  if (child == -1)
  {
    restoreDataSegment(dataseg);
    return;
  }
  processWaitingOn[currentProcess] = child;
  processActive[currentProcess] = 2;
  if (processActive[child] == 0)
  {
    processActive[currentProcess] = 1;
  }
  restoreDataSegment(dataseg);

  state = 2;
  while (state == 2)
  {
    dataseg = setKernelDataSegment();
    state = processActive[currentProcess];
    restoreDataSegment(dataseg);
  }
}
