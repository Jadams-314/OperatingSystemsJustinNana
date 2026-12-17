/* tstpr2.c - Nana and Justin - Project D */
main()
{
  enableInterrupts();
  syscall(0, "tstpr2 is working!\r\n");
  syscall(5);
  while (1);
}
