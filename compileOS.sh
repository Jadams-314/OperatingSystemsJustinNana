# compileOS.sh - Nana and Justin - Project D
dd if=/dev/zero of=diskc.img bs=512 count=1000
nasm bootload.asm
dd if=bootload of=diskc.img bs=512 count=1 conv=notrunc
bcc -ansi -c -o kernel_c.o kernel.c
as86 -o kernel_asm.o kernel.asm
ld86 -d -o kernel kernel_c.o kernel_asm.o
gcc -o loadFile loadFile.c
./loadFile kernel
as86 -o userlib.o userlib.asm
bcc -ansi -c -o shell.o shell.c
ld86 -d -o shell shell.o userlib.o
./loadFile shell
bcc -ansi -c -o tstpr1.o tstpr1.c
ld86 -d -o tstpr1 tstpr1.o userlib.o
./loadFile tstpr1
bcc -ansi -c -o tstpr2.o tstpr2.c
ld86 -d -o tstpr2 tstpr2.o userlib.o
./loadFile tstpr2
./loadFile message.txt
bcc -ansi -c -o number.o number.c
ld86 -d -o number number.o userlib.o
./loadFile number
bcc -ansi -c -o letter.o letter.c
ld86 -d -o letter letter.o userlib.o
./loadFile letter
cp shell shell2
./loadFile shell2
