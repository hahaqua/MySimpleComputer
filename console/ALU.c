#include <console.h>
#include <sc.h>

int
checkOverflow (int accumulator)
{
  if (accumulator > 32767 || accumulator < -32768)
    {
      sc_regSet (OVERFLOW_OPERATION, 1);
      return -1;
    }
  return 0;
}

int
ALU (int command, int operand)
{
  int value;

  // Для команд, которые используют operand как адрес, сначала получаем
  // значение
  if (command != 0x33) // NOT — особая команда, не требует загрузки operand как
                       // значения
    {
      if (sc_memoryGet (operand, &value) == -1)
        {
          sc_regSet (OUT_OF_MEMORY_BOUNDS, 1);
          return -1;
        }
    }

  switch (command)
    {
    case 0x1E: // ADD
      accumulator += value;
      if (checkOverflow (accumulator) == -1)
        return -1;
      count++;
      break;

    case 0x1F: // SUB
      accumulator -= value;
      if (checkOverflow (accumulator) == -1)
        return -1;
      count++;
      break;

    case 0x20: // DIVIDE
      if (value == 0)
        {
          sc_regSet (DIVISION_ERR_BY_ZERO, 1);
          return -1;
        }
      accumulator /= value;
      count++;
      break;

    case 0x21: // MUL
      accumulator *= value;
      if (checkOverflow (accumulator) == -1)
        return -1;
      count++;
      break;

    case 0x4C:
      { // SUBC
        int addr, val1;
        if (sc_memoryGet (accumulator, &addr) == -1
            || sc_memoryGet (operand, &val1) == -1)
          {
            sc_regSet (OUT_OF_MEMORY_BOUNDS, 1);
            return -1;
          }

        // Здесь необходимо учитывать флаг заимствования, если это нужно
        int borrow_flag = 0; // Флаг заимствования (если это необходимо)
        accumulator = val1 - addr - borrow_flag;
        if (checkOverflow (accumulator) == -1)
          return -1;
        count++;
        break;
      }

    case 0x33:
      { // NOT
        int result = ~accumulator;
        if (sc_memorySet (operand, result) == -1)
          {
            sc_regSet (OUT_OF_MEMORY_BOUNDS, 1);
            return -1;
          }
        count++;
        break;
      }

    default:
      return -1;
    }

  return 0;
}
