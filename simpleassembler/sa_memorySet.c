#include "../include/mySimpleComputer.h"
#include "../mySimpleComputer/sc.h"
#include "simpleassembler.h"

int
sa_memorySet (int address, int value)
{
  if ((address < 0 || address >= 128))
    {
      sc_regSet (OUT_OF_MEMORY_BOUNDS, 1);
      printf ("OUT_OF_MEMORY_BOUNDS, address: %x\n", address);
      return -1;
    }
  memory[address] = value;
  return 0;
}
