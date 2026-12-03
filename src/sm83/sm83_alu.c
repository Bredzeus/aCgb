#include "sm83_alu.h"
#include "sm83_common.h"
#include <stdbool.h>

static uint8_t set_flags(sm83_alu_op_t op, uint8_t flags, uint8_t result, bool carry, bool half_carry);

void sm83_alu_execute(sm83_alu_op_t op, sm83_alu_t* operands) {
  const uint8_t start = operands->primary;
  bool carry = false;
  bool half_carry = false;
  switch(op) {
    case SM83_ALU_OP_ADD: {
      operands->primary += operands->secondary;
      carry = (start > operands->primary);
      half_carry = (start <= 0x0F && operands->primary > 0x0F);
      break;
    }
    case SM83_ALU_OP_ADC: {
      const uint8_t c_val = ((operands->flags & FLAG_CARRY) ? 1U : 0U);
      operands->primary += operands->secondary;
      operands->primary += c_val;
      carry = (start > operands->primary);
      half_carry = (start <= 0x0F && operands->primary > 0x0F);
      break;
    }
    case SM83_ALU_OP_SUB: {
      operands->primary -= operands->secondary;
      carry = (start < operands->primary);
      half_carry = (start > 0x0F && operands->primary <= 0x0F);
      break;
    }
    case SM83_ALU_OP_SBC: {
      const uint8_t c_val = ((operands->flags & FLAG_CARRY) ? 1U : 0U);
      operands->primary -= operands->secondary;
      operands->primary -= c_val;
      carry = (start < operands->primary);
      half_carry = (start > 0x0F && operands->primary <= 0x0F);
      break;
    }
    case SM83_ALU_OP_INC: {
      operands->primary++;
      half_carry = (start <= 0x0F && operands->primary > 0x0F);
      break;
    }
    case SM83_ALU_OP_DEC: {
      operands->primary--;
      half_carry = (start > 0x0F && operands->primary <= 0x0F);
      break;
    }
    case SM83_ALU_OP_AND: {
      operands->primary &= operands->secondary;
      break;
    }
    case SM83_ALU_OP_OR: {
      operands->primary |= operands->secondary;
      break;
    }
    case SM83_ALU_OP_XOR: {
      operands->primary ^= operands->secondary;
      break;
    }
    default:
      break;
  }

  operands->flags = set_flags(op, operands->flags, operands->primary, carry, half_carry);
}

uint8_t set_flags(sm83_alu_op_t op, uint8_t flags, uint8_t result, bool carry, bool half_carry) {
  uint8_t retval = flags;
  if(result == 0) {
    retval |= FLAG_ZERO;
  } else {
    retval &= ~FLAG_ZERO;
  }
  switch(op) {
    case SM83_ALU_OP_ADD:
    case SM83_ALU_OP_ADC:
      retval &= ~FLAG_SUB;
      if (half_carry) {
        retval |= FLAG_HALF_CARRY;
      } else {
        retval &= ~FLAG_HALF_CARRY;
      }
      if (carry) {
        retval |= FLAG_CARRY;
      } else {
        retval &= ~FLAG_CARRY;
      }
      break;
    case SM83_ALU_OP_SUB:
    case SM83_ALU_OP_SBC:
      retval |= FLAG_SUB;
      if (half_carry) {
        retval |= FLAG_HALF_CARRY;
      } else {
        retval &= ~FLAG_HALF_CARRY;
      }
      if (carry) {
        retval |= FLAG_CARRY;
      } else {
        retval &= ~FLAG_CARRY;
      }
      break;
    case SM83_ALU_OP_INC:
      retval &= ~FLAG_SUB;
      if (half_carry) {
        retval |= FLAG_HALF_CARRY;
      } else {
        retval &= ~FLAG_HALF_CARRY;
      }
      break;
    case SM83_ALU_OP_DEC:
      retval |= FLAG_SUB;
      if (half_carry) {
        retval |= FLAG_HALF_CARRY;
      } else {
        retval &= ~FLAG_HALF_CARRY;
      }
      break;
    case SM83_ALU_OP_AND:
      retval &= ~FLAG_SUB;
      retval |= FLAG_HALF_CARRY;
      retval &= ~FLAG_CARRY;
      break;
    case SM83_ALU_OP_XOR:
      retval &= ~FLAG_SUB;
      retval &= ~FLAG_HALF_CARRY;
      retval &= ~FLAG_CARRY;
      break;
    default:
      break;
  }
  return retval;
}

void sm83_alu16_execute(sm83_alu_op_t op, sm83_alu16_t* operands) {
  const uint16_t start = operands->primary;
  switch(op) {
    case SM83_ALU_OP_ADD: {
      operands->primary += operands->secondary;
      if (start > operands->primary) {
        operands->flags |= FLAG_CARRY;
      } else {
        operands->flags &= ~FLAG_CARRY;
      }
      operands->flags &= ~FLAG_SUB;
      break;
    }
    default:
      break;
  }
}