#include <assert.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include <X11/Xlib.h>
#include <X11/Xutil.h>

// TODO: make blargg test 11 pass.

#define MIN(x, y) ((x) < (y) ? (x) : (y))

#define BTB "%c%c%c%c%c%c%c%c"
#define BYTE_TO_BINARY(byte)  \
  (byte & 0x80 ? '1' : '0'), \
  (byte & 0x40 ? '1' : '0'), \
  (byte & 0x20 ? '1' : '0'), \
  (byte & 0x10 ? '1' : '0'), \
  (byte & 0x08 ? '1' : '0'), \
  (byte & 0x04 ? '1' : '0'), \
  (byte & 0x02 ? '1' : '0'), \
  (byte & 0x01 ? '1' : '0')

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

enum Opcode {
    NOP,
    LD_BC_U16,
    LD_MBC_A,
    INC_BC,
    INC_B,
    DEC_B,
    LD_B_U8,
    RLCA,
    LD_MU16_SP,
    ADD_HL_BC,
    LD_A_MBC,
    DEC_BC,
    INC_C,
    DEC_C,
    LD_C_U8,
    RRCA,
    STOP,
    LD_DE_U16,
    LD_MDE_A,
    INC_DE,
    INC_D,
    DEC_D,
    LD_D_U8,
    RLA,
    JR_S8,
    ADD_HL_DE,
    LD_A_MDE,
    DEC_DE,
    INC_E,
    DEC_E,
    LD_E_U8,
    RRA,
    JR_NZ_S8,
    LD_HL_U16,
    LD_MPHL_A,
    INC_HL,
    INC_H,
    DEC_H,
    LD_H_U8,
    DAA,
    JR_Z_S8,
    ADD_HL_HL,
    LD_A_MPHL,
    DEC_HL,
    INC_L,
    DEC_L,
    LD_L_U8,
    CPL,
    JR_NC_S8,
    LD_SP_U16,
    LD_MMHL_A,
    INC_SP,
    INC_MHL,
    DEC_MHL,
    LD_MHL_U8,
    SCF,
    JR_C_S8,
    ADD_HL_SP,
    LD_A_MMHL,
    DEC_SP,
    INC_A,
    DEC_A,
    LD_A_U8,
    CCF,
    LD_B_B,
    LD_B_C,
    LD_B_D,
    LD_B_E,
    LD_B_H,
    LD_B_L,
    LD_B_MHL,
    LD_B_A,
    LD_C_B,
    LD_C_C,
    LD_C_D,
    LD_C_E,
    LD_C_H,
    LD_C_L,
    LD_C_MHL,
    LD_C_A,
    LD_D_B,
    LD_D_C,
    LD_D_D,
    LD_D_E,
    LD_D_H,
    LD_D_L,
    LD_D_MHL,
    LD_D_A,
    LD_E_B,
    LD_E_C,
    LD_E_D,
    LD_E_E,
    LD_E_H,
    LD_E_L,
    LD_E_MHL,
    LD_E_A,
    LD_H_B,
    LD_H_C,
    LD_H_D,
    LD_H_E,
    LD_H_H,
    LD_H_L,
    LD_H_MHL,
    LD_H_A,
    LD_L_B,
    LD_L_C,
    LD_L_D,
    LD_L_E,
    LD_L_H,
    LD_L_L,
    LD_L_MHL,
    LD_L_A,
    LD_MHL_B,
    LD_MHL_C,
    LD_MHL_D,
    LD_MHL_E,
    LD_MHL_H,
    LD_MHL_L,
    HALT,
    LD_MHL_A,
    LD_A_B,
    LD_A_C,
    LD_A_D,
    LD_A_E,
    LD_A_H,
    LD_A_L,
    LD_A_MHL,
    LD_A_A,
    ADD_B,
    ADD_C,
    ADD_D,
    ADD_E,
    ADD_H,
    ADD_L,
    ADD_MHL,
    ADD_A,
    ADC_B,
    ADC_C,
    ADC_D,
    ADC_E,
    ADC_H,
    ADC_L,
    ADC_MHL,
    ADC_A,
    SUB_B,
    SUB_C,
    SUB_D,
    SUB_E,
    SUB_H,
    SUB_L,
    SUB_MHL,
    SUB_A,
    SBC_B,
    SBC_C,
    SBC_D,
    SBC_E,
    SBC_H,
    SBC_L,
    SBC_MHL,
    SBC_A,
    AND_B,
    AND_C,
    AND_D,
    AND_E,
    AND_H,
    AND_L,
    AND_MHL,
    AND_A,
    XOR_B,
    XOR_C,
    XOR_D,
    XOR_E,
    XOR_H,
    XOR_L,
    XOR_MHL,
    XOR_A,
    OR_B,
    OR_C,
    OR_D,
    OR_E,
    OR_H,
    OR_L,
    OR_MHL,
    OR_A,
    CP_B,
    CP_C,
    CP_D,
    CP_E,
    CP_H,
    CP_L,
    CP_MHL,
    CP_A,
    RET_NZ,
    POP_BC,
    JP_NZ_U16,
    JP_U16,
    CALL_NZ_U16,
    PUSH_BC,
    ADD_U8,
    RST_0X00,
    RET_Z,
    RET,
    JP_Z_U16,
    PREFIX,
    CALL_Z_U16,
    CALL_U16,
    ADC_U8,
    RST_0X08,
    RET_NC,
    POP_DE,
    JP_NC_U16,
    UNUSED_D3,
    CALL_NC_U16,
    PUSH_DE,
    SUB_U8,
    RST_0X10,
    RET_C,
    RETI,
    JP_C_U16,
    UNUSED_DB,
    CALL_C_U16,
    UNUSED_DD,
    SBC_U8,
    RST_0X18,
    LDH_MU8_A,
    POP_HL,
    LDH_MC_A,
    UNUSED_E3,
    UNUSED_E4,
    PUSH_HL,
    AND_U8,
    RST_0X20,
    ADD_SP_S8,
    JP_HL,
    LD_MU16_A,
    UNUSED_EB,
    UNUSED_EC,
    UNUSED_ED,
    XOR_U8,
    RST_0X28,
    LD_A_MU8,
    POP_AF,
    LDH_A_MC,
    DI,
    UNUSED_F4,
    PUSH_AF,
    OR_U8,
    RST_0X30,
    LD_HL_SP_U8,
    LD_SP_HL,
    LD_A_MU16,
    EI,
    UNUSED_FC,
    UNUSED_FD,
    CP_U8,
    RST_0X38,
};

enum {
    RLC_B,
    RLC_C,
    RLC_D,
    RLC_E,
    RLC_H,
    RLC_L,
    RLC_MHL,
    RLC_A,
    RRC_B,
    RRC_C,
    RRC_D,
    RRC_E,
    RRC_H,
    RRC_L,
    RRC_MHL,
    RRC_A,
    RL_B,
    RL_C,
    RL_D,
    RL_E,
    RL_H,
    RL_L,
    RL_MHL,
    RL_A,
    RR_B,
    RR_C,
    RR_D,
    RR_E,
    RR_H,
    RR_L,
    RR_MHL,
    RR_A,
    SLA_B,
    SLA_C,
    SLA_D,
    SLA_E,
    SLA_H,
    SLA_L,
    SLA_MHL,
    SLA_A,
    SRA_B,
    SRA_C,
    SRA_D,
    SRA_E,
    SRA_H,
    SRA_L,
    SRA_MHL,
    SRA_A,
    SWAP_B,
    SWAP_C,
    SWAP_D,
    SWAP_E,
    SWAP_H,
    SWAP_L,
    SWAP_MHL,
    SWAP_A,
    SRL_B,
    SRL_C,
    SRL_D,
    SRL_E,
    SRL_H,
    SRL_L,
    SRL_MHL,
    SRL_A,
    BIT_0_B,
    BIT_0_C,
    BIT_0_D,
    BIT_0_E,
    BIT_0_H,
    BIT_0_L,
    BIT_0_MHL,
    BIT_0_A,
    BIT_1_B,
    BIT_1_C,
    BIT_1_D,
    BIT_1_E,
    BIT_1_H,
    BIT_1_L,
    BIT_1_MHL,
    BIT_1_A,
    BIT_2_B,
    BIT_2_C,
    BIT_2_D,
    BIT_2_E,
    BIT_2_H,
    BIT_2_L,
    BIT_2_MHL,
    BIT_2_A,
    BIT_3_B,
    BIT_3_C,
    BIT_3_D,
    BIT_3_E,
    BIT_3_H,
    BIT_3_L,
    BIT_3_MHL,
    BIT_3_A,
    BIT_4_B,
    BIT_4_C,
    BIT_4_D,
    BIT_4_E,
    BIT_4_H,
    BIT_4_L,
    BIT_4_MHL,
    BIT_4_A,
    BIT_5_B,
    BIT_5_C,
    BIT_5_D,
    BIT_5_E,
    BIT_5_H,
    BIT_5_L,
    BIT_5_MHL,
    BIT_5_A,
    BIT_6_B,
    BIT_6_C,
    BIT_6_D,
    BIT_6_E,
    BIT_6_H,
    BIT_6_L,
    BIT_6_MHL,
    BIT_6_A,
    BIT_7_B,
    BIT_7_C,
    BIT_7_D,
    BIT_7_E,
    BIT_7_H,
    BIT_7_L,
    BIT_7_MHL,
    BIT_7_A,
    RES_0_B,
    RES_0_C,
    RES_0_D,
    RES_0_E,
    RES_0_H,
    RES_0_L,
    RES_0_MHL,
    RES_0_A,
    RES_1_B,
    RES_1_C,
    RES_1_D,
    RES_1_E,
    RES_1_H,
    RES_1_L,
    RES_1_MHL,
    RES_1_A,
    RES_2_B,
    RES_2_C,
    RES_2_D,
    RES_2_E,
    RES_2_H,
    RES_2_L,
    RES_2_MHL,
    RES_2_A,
    RES_3_B,
    RES_3_C,
    RES_3_D,
    RES_3_E,
    RES_3_H,
    RES_3_L,
    RES_3_MHL,
    RES_3_A,
    RES_4_B,
    RES_4_C,
    RES_4_D,
    RES_4_E,
    RES_4_H,
    RES_4_L,
    RES_4_MHL,
    RES_4_A,
    RES_5_B,
    RES_5_C,
    RES_5_D,
    RES_5_E,
    RES_5_H,
    RES_5_L,
    RES_5_MHL,
    RES_5_A,
    RES_6_B,
    RES_6_C,
    RES_6_D,
    RES_6_E,
    RES_6_H,
    RES_6_L,
    RES_6_MHL,
    RES_6_A,
    RES_7_B,
    RES_7_C,
    RES_7_D,
    RES_7_E,
    RES_7_H,
    RES_7_L,
    RES_7_MHL,
    RES_7_A,
    SET_0_B,
    SET_0_C,
    SET_0_D,
    SET_0_E,
    SET_0_H,
    SET_0_L,
    SET_0_MHL,
    SET_0_A,
    SET_1_B,
    SET_1_C,
    SET_1_D,
    SET_1_E,
    SET_1_H,
    SET_1_L,
    SET_1_MHL,
    SET_1_A,
    SET_2_B,
    SET_2_C,
    SET_2_D,
    SET_2_E,
    SET_2_H,
    SET_2_L,
    SET_2_MHL,
    SET_2_A,
    SET_3_B,
    SET_3_C,
    SET_3_D,
    SET_3_E,
    SET_3_H,
    SET_3_L,
    SET_3_MHL,
    SET_3_A,
    SET_4_B,
    SET_4_C,
    SET_4_D,
    SET_4_E,
    SET_4_H,
    SET_4_L,
    SET_4_MHL,
    SET_4_A,
    SET_5_B,
    SET_5_C,
    SET_5_D,
    SET_5_E,
    SET_5_H,
    SET_5_L,
    SET_5_MHL,
    SET_5_A,
    SET_6_B,
    SET_6_C,
    SET_6_D,
    SET_6_E,
    SET_6_H,
    SET_6_L,
    SET_6_MHL,
    SET_6_A,
    SET_7_B,
    SET_7_C,
    SET_7_D,
    SET_7_E,
    SET_7_H,
    SET_7_L,
    SET_7_MHL,
    SET_7_A,
};

enum {
    JOYPAD = 0x00,
    DIVIDER = 0x04,
    TIMER = 0x05,
    TIMER_MOD = 0x06,
    TIMER_CONTROL = 0x07,
    INT_FLAG = 0x0F,
    LCD_CONTROL = 0x40,
    LCD_STATUS = 0x41,
    SCROLL_Y = 0x42,
    SCROLL_X = 0x43,
    LCD_Y = 0x44,
    LCD_Y_CMP = 0x45,
    DMA = 0x46,
    BG_PALETTE = 0x47,
    O0_PALETTE = 0x48,
    O1_PALETTE = 0x49,
    WINDOW_Y = 0x4A,
    WINDOW_X = 0x4B,
    BOOTED = 0x50,
};

enum {
    INT_VBLANK = 1 << 0,
    INT_STATUS = 1 << 1,
    INT_TIMER = 1 << 2,
    INT_SERIAL = 1 << 3,
    INT_JOYPAD = 1 << 4,
};

enum {
    MODE_HBLANK,
    MODE_VBLANK,
    MODE_OAM,
    MODE_VRAM,
};

enum {
    MBC = 0x147,
};

enum {
    SRC_HBLANK = 1 << 3,
    SRC_VBLANK = 1 << 4,
    SRC_OAM = 1 << 5,
    SRC_LYC = 1 << 6,
};

#define LCD_HEIGHT 144
#define LCD_WIDTH  160

typedef struct {
    u8 rom[2 * 1024 * 1024];
    u8 ram[0x2000];
    u8 vram[0x2000];
    u8 boot_rom[0x100];
    u8 oam[0xa0];
    u8 io_registers[0x80];
    u8 high_ram[0x7F];


    u8 ie; // Interrupt enable byte at 0xFFFF
    u8 input; // All 8 input bits 0-3: direction 4-7: action.

    u16 pc, sp;
    u8 a;
    struct {
        u8 unused: 3;
        u8 c: 1;
        u8 h: 1;
        u8 n: 1;
        u8 z: 1;
    } flags;
    union {
        struct {
            u8 c;
            u8 b;
        } byte;
        u16 word;
    } bc;
    union {
        struct {
            u8 e;
            u8 d;
        } byte;
        u16 word;
    } de;
    union {
        struct {
            u8 l;
            u8 h;
        } byte;
        u16 word;
    } hl;

    u8 screen[LCD_HEIGHT][LCD_WIDTH];
    u16 cycles_in_scanline;
    u8 ime, ime_scheduled;
    u8 line_drawn;
    u8 window_line;
    u8 halted;
    u8 cycles_left_in_dma; // The amount of cycles left until the end of the DMA transfer.
    u8 cycles_in_divider;
    u16 cycles_in_timer;
} GameBoy;

u8 gb_read_u8(GameBoy *gb, u16 address) {
    if (address < 0x100 && !gb->io_registers[BOOTED]) {
        return gb->boot_rom[address];
    } else if (address < 0x7FFF && !gb->cycles_left_in_dma) {
        //if (gb->rom[MBC] == 1)
        //else
            return gb->rom[address];
    } else if (address >= 0x8000 && address < 0xA000 && !gb->cycles_left_in_dma && (gb->io_registers[LCD_STATUS] & 3) != MODE_VRAM) {
        return gb->vram[address - 0x8000];
    } else if (address >= 0xC000 && address < 0xE000 && !gb->cycles_left_in_dma) {
        return gb->ram[address - 0xC000];
    } else if (address >= 0xE000 && address < 0xFE00 && !gb->cycles_left_in_dma) {
        return gb->ram[address - 0xE000];
    } else if (address >= 0xFE00 && address < 0xFE9F && !gb->cycles_left_in_dma && (gb->io_registers[LCD_STATUS] & 3) < 2) {
        return gb->oam[address - 0xFE00];
    } else if (address >= 0xFF00 && address < 0xFF80 && !gb->cycles_left_in_dma) {
        if (address - 0xFF00 == JOYPAD) {
            u8 value = (gb->io_registers[JOYPAD] & 0xF0) | 0x0F;
            if (!(gb->io_registers[JOYPAD] & (1 << 4)))
                value &= (~gb->input & 0x0F) | 0xF0;
            if (!(gb->io_registers[JOYPAD] & (1 << 5)))
                value &= (~gb->input >> 4) | 0xF0;
            return value;
        }
        return gb->io_registers[address - 0xFF00];
    } else if (address >= 0xFF80 && address < 0xFFFF) {
        return gb->high_ram[address - 0xFF80];
    } else if (address == 0xFFFF && !gb->cycles_left_in_dma) {
        return gb->ie;
    }
    return 0;
}

u16 gb_read_imm8(GameBoy *gb) {
    return gb_read_u8(gb, gb->pc++);
}

u16 gb_read_u16(GameBoy *gb, u16 address) {
    return gb_read_u8(gb, address) | (gb_read_u8(gb, address + 1) << 8);
}

u16 gb_read_imm16(GameBoy *gb) {
    u16 value = gb_read_u16(gb, gb->pc);
    gb->pc += 2;
    return value;
}

void gb_write_u8(GameBoy *gb, u16 address, u8 value) {
    if (address >= 0xC000 && address < 0xE000 && !gb->cycles_left_in_dma) {
        gb->ram[address - 0xC000] = value;
    } else if (address >= 0x8000 && address < 0xA000 && !gb->cycles_left_in_dma && (gb->io_registers[LCD_STATUS] & 3) != MODE_VRAM) {
#if 0
        if (address >= 0x9800 && address < 0x9C00)
            fprintf(stderr, "background write %.2x to %.4x at PC:%.4x\n", value, address, gb->pc);
        if (address >= 0x9C00 && address < 0xA000)
            fprintf(stderr, "window write %.2x to %.4x at %.4x\n", value, address, gb->pc);
#endif
        gb->vram[address - 0x8000] = value;
    } else if (address >= 0xE000 && address < 0xFE00 && !gb->cycles_left_in_dma) {
        gb->ram[address - 0xE000] = value;
    } else if (address >= 0xFE00 && address < 0xFE9F && !gb->cycles_left_in_dma && (gb->io_registers[LCD_STATUS] & 3) < 2) {
        gb->oam[address - 0xFE00] = value;
    } else if (address >= 0xFF00 && address < 0xFF80 && !gb->cycles_left_in_dma) {
        if (address - 0xFF00 == DMA) {
            u16 start = value << 8;
            for (u16 i = start; i < start + sizeof(gb->oam); i++)
                gb_write_u8(gb, i - start + 0xFE00, gb_read_u8(gb, i));
            gb->cycles_left_in_dma = 160;
        } else if (address - 0xFF00 == DIVIDER) {
            gb->io_registers[DIVIDER] = 0;
        } else {
            gb->io_registers[address - 0xFF00] = value;
        }
    } else if (address >= 0xFF80 && address < 0xFFFF) {
        gb->high_ram[address - 0xFF80] = value;
    } else if (address == 0xFFFF && !gb->cycles_left_in_dma) {
        gb->ie = value;
    }
}

void gb_write_u16(GameBoy *gb, u16 address, u16 value) {
    gb_write_u8(gb, address, value & 0xFF);
    gb_write_u8(gb, address + 1, value >> 8);
}

void gb_push(GameBoy *gb, u16 value) {
    gb->sp -= 2;
    gb_write_u16(gb, gb->sp, value);
}

u16 gb_pop(GameBoy *gb) {
    u16 value = gb_read_u16(gb, gb->sp);
    gb->sp += 2;
    return value;
}

void gb_call(GameBoy *gb, u16 address) {
    gb_push(gb, gb->pc);
    gb->pc = address;
}

void gb_ret(GameBoy *gb) {
    gb->pc = gb_pop(gb);
}

void gb_add(GameBoy *gb, u8 value) {
    gb->flags.h = (gb->a & 0xF) + (value & 0xF) > 0xF;
    gb->flags.c = (u16)(gb->a + value) > 0xFF;
    gb->a += value;
    gb->flags.z = !gb->a;
    gb->flags.n = 0;
}

void gb_adc(GameBoy *gb, u8 value) {
    gb->flags.h = (gb->a & 0xF) + (value & 0xF) + gb->flags.c > 0xF;
    u8 result_c = (u16)(gb->a + value + gb->flags.c) > 0xFF;
    gb->a += value + gb->flags.c;
    gb->flags.c = result_c;
    gb->flags.z = !gb->a;
    gb->flags.n = 0;
}

void gb_add_hl(GameBoy *gb, u16 value) {
    gb->flags.h = (gb->hl.word & 0x7FF) + (value & 0x7FF) > 0x7FF;
    gb->flags.c = (u32)(gb->hl.word + value) > 0xFFFF;
    gb->hl.word += value;
    gb->flags.n = 0;
}

void gb_sub(GameBoy *gb, u8 value) {
    gb->flags.h = (gb->a & 0xF) < (value & 0xF);
    gb->flags.c = (u16)(gb->a - value) > 0xFF;
    gb->a -= value;
    gb->flags.z = !gb->a;
    gb->flags.n = 1;
}

void gb_sbc(GameBoy *gb, u8 value) {
    gb->flags.h = (gb->a & 0xF) < (value & 0xF) + gb->flags.c;
    u8 result_c = (u16)(gb->a - value - gb->flags.c) > 0xFF;
    gb->a -= value + gb->flags.c;
    gb->flags.c = result_c;
    gb->flags.z = !gb->a;
    gb->flags.n = 1;
}

void gb_and(GameBoy *gb, u8 value) {
    gb->a &= value;
    gb->flags.h = 1;
    gb->flags.c = 0;
    gb->flags.z = !gb->a;
    gb->flags.n = 0;
}

void gb_xor(GameBoy *gb, u8 value) {
    gb->a ^= value;
    gb->flags.h = 0;
    gb->flags.c = 0;
    gb->flags.z = !gb->a;
    gb->flags.n = 0;
}

void gb_or(GameBoy *gb, u8 value) {
    gb->a |= value;
    gb->flags.h = 0;
    gb->flags.c = 0;
    gb->flags.z = !gb->a;
    gb->flags.n = 0;
}

void gb_cp(GameBoy *gb, u8 value) {
    gb->flags.n = 1;
    gb->flags.c = gb->a < value;
    gb->flags.z = gb->a == value;
    gb->flags.h = (gb->a & 0xF) < (value & 0xF);
}

u8 gb_rlc(GameBoy *gb, u8 value) {
    gb->flags.c = !!(value & (1 << 7));
    value = (value << 1) | gb->flags.c;
    gb->flags.z = !value;
    gb->flags.n = 0;
    gb->flags.h = 0;
    return value;
}

u8 gb_rl(GameBoy *gb, u8 value) {
    u8 carry = gb->flags.c;
    gb->flags.c = !!(value & (1 << 7));
    value = (value << 1) | carry;
    gb->flags.z = !value;
    gb->flags.n = 0;
    gb->flags.h = 0;
    return value;
}

u8 gb_rrc(GameBoy *gb, u8 value) {
    gb->flags.c = value & 1;
    value = (value >> 1) | (gb->flags.c << 7);
    gb->flags.z = !value;
    gb->flags.n = 0;
    gb->flags.h = 0;
    return value;
}

u8 gb_rr(GameBoy *gb, u8 value) {
    u8 carry = gb->flags.c;
    gb->flags.c = value & 1;
    value = (value >> 1) | (carry << 7);
    gb->flags.z = !value;
    gb->flags.n = 0;
    gb->flags.h = 0;
    return value;
}

u8 gb_sla(GameBoy *gb, u8 value) {
    gb->flags.c = !!(value & (1 << 7));
    value <<= 1;
    gb->flags.z = !value;
    gb->flags.n = 0;
    gb->flags.h = 0;
    return value;
}

u8 gb_sra(GameBoy *gb, u8 value) {
    gb->flags.c = value & 1;
    value = (value >> 1) | (value & (1 << 7));
    gb->flags.z = !value;
    gb->flags.n = 0;
    gb->flags.h = 0;
    return value;
}

u8 gb_srl(GameBoy *gb, u8 value) {
    gb->flags.c = value & 1;
    value >>= 1;
    gb->flags.z = !value;
    gb->flags.n = 0;
    gb->flags.h = 0;
    return value;
}

u8 gb_swap(GameBoy *gb, u8 value) {
    value = ((value & 0xF0) >> 4) | ((value & 0x0F) << 4);
    gb->flags.z = !value;
    gb->flags.c = 0;
    gb->flags.n = 0;
    gb->flags.h = 0;
    return value;
}

u8 gb_res(u8 bit, u8 value) {
    return value & ~(1 << bit);
}

u8 gb_set(u8 bit, u8 value) {
    return value | (1 << bit);
}

void gb_bit(GameBoy *gb, u8 bit, u8 value) {
    gb->flags.z = !(value & (1 << bit));
    gb->flags.n = 0;
    gb->flags.h = 1;
}

int gb_step(GameBoy *gb) {
    u8 inst;
    if (gb->halted)
        inst = NOP;
    else
        inst = gb_read_imm8(gb);
    u8 cycles = 0xFF;
    switch (inst) {
    case NOP:
        cycles = 4;
        break;
    case LD_BC_U16:
        gb->bc.word = gb_read_imm16(gb);
        cycles = 12;
        break;
    case LD_MBC_A:
        gb_write_u8(gb, gb->bc.word, gb->a);
        cycles = 8;
        break;
    case INC_BC:
        ++gb->bc.word;
        cycles = 8;
        break;
    case INC_B:
        ++gb->bc.byte.b;
        gb->flags.z = !gb->bc.byte.b;
        gb->flags.n = 0;
        gb->flags.h = !(gb->bc.byte.b & 0x0F);
        cycles = 4;
        break;
    case DEC_B:
        --gb->bc.byte.b;
        gb->flags.z = !gb->bc.byte.b;
        gb->flags.n = 1;
        gb->flags.h = (gb->bc.byte.b & 0x0F) == 0x0F;
        cycles = 4;
        break;
    case LD_B_U8:
        gb->bc.byte.b = gb_read_imm8(gb);
        cycles = 8;
        break;
    case RLCA:
        gb->flags.z = 0;
        gb->flags.n = 0;
        gb->flags.h = 0;
        gb->flags.c = !!(gb->a & (1 << 7));
        gb->a = (gb->a << 1) | gb->flags.c;
        cycles = 4;
        break;
    case LD_MU16_SP:
        gb_write_u16(gb, gb_read_imm16(gb), gb->sp);
        cycles = 20;
        break;
    case ADD_HL_BC:
        gb_add_hl(gb, gb->bc.word);
        cycles = 8;
        break;
    case LD_A_MBC:
        gb->a = gb_read_u8(gb, gb->bc.word);
        cycles = 8;
        break;
    case DEC_BC:
        --gb->bc.word;
        cycles = 8;
        break;
    case INC_C:
        ++gb->bc.byte.c;
        gb->flags.z = !gb->bc.byte.c;
        gb->flags.n = 0;
        gb->flags.h = !(gb->bc.byte.c & 0x0F);
        cycles = 4;
        break;
    case DEC_C:
        --gb->bc.byte.c;
        gb->flags.z = !gb->bc.byte.c;
        gb->flags.n = 1;
        gb->flags.h = (gb->bc.byte.c & 0x0F) == 0x0F;
        cycles = 4;
        break;
    case LD_C_U8:
        gb->bc.byte.c = gb_read_imm8(gb);
        cycles = 8;
        break;
    case RRCA:
        gb->flags.z = 0;
        gb->flags.n = 0;
        gb->flags.h = 0;
        gb->flags.c = gb->a & 1;
        gb->a = (gb->a >> 1) | (gb->flags.c << 7);
        cycles = 4;
        break;
    case STOP:
        gb->halted = 1;
        gb->io_registers[DIVIDER] = 0;
        cycles = 4;
        break;
    case LD_DE_U16:
        gb->de.word = gb_read_imm16(gb);
        cycles = 12;
        break;
    case LD_MDE_A:
        gb_write_u8(gb, gb->de.word, gb->a);
        cycles = 8;
        break;
    case INC_DE:
        ++gb->de.word;
        cycles = 8;
        break;
    case INC_D:
        ++gb->de.byte.d;
        gb->flags.z = !gb->de.byte.d;
        gb->flags.n = 0;
        gb->flags.h = !(gb->de.byte.d & 0x0F);
        cycles = 4;
        break;
    case DEC_D:
        --gb->de.byte.d;
        gb->flags.z = !gb->de.byte.d;
        gb->flags.n = 1;
        gb->flags.h = (gb->de.byte.d & 0x0F) == 0x0F;
        cycles = 4;
        break;
    case LD_D_U8:
        gb->de.byte.d = gb_read_imm8(gb);
        cycles = 8;
        break;
    case RLA: {
        gb->flags.z = 0;
        gb->flags.n = 0;
        gb->flags.h = 0;
        u8 carry = gb->flags.c;
        gb->flags.c = !!(gb->a & (1 << 7));
        gb->a = (gb->a << 1) | carry;
        cycles = 4;
        break;
    }
    case JR_S8:
        gb->pc += (s8)gb_read_imm8(gb);
        cycles = 12;
        break;
    case ADD_HL_DE:
        gb_add_hl(gb, gb->de.word);
        cycles = 8;
        break;
    case LD_A_MDE:
        gb->a = gb_read_u8(gb, gb->de.word);
        cycles = 8;
        break;
    case DEC_DE:
        --gb->de.word;
        cycles = 8;
        break;
    case INC_E:
        ++gb->de.byte.e;
        gb->flags.z = !gb->de.byte.e;
        gb->flags.n = 0;
        gb->flags.h = !(gb->de.byte.e & 0x0F);
        cycles = 4;
        break;
    case DEC_E:
        --gb->de.byte.e;
        gb->flags.z = !gb->de.byte.e;
        gb->flags.n = 1;
        gb->flags.h = (gb->de.byte.e & 0x0F) == 0x0F;
        cycles = 4;
        break;
    case LD_E_U8:
        gb->de.byte.e = gb_read_imm8(gb);
        cycles = 8;
        break;
    case RRA: {
        gb->flags.z = 0;
        gb->flags.n = 0;
        gb->flags.h = 0;
        u8 carry = gb->flags.c;
        gb->flags.c = gb->a & 1;
        gb->a = (gb->a >> 1) | (carry << 7);
        cycles = 4;
        break;
    }
    case JR_NZ_S8:
        if (!gb->flags.z) {
            gb->pc += (s8)gb_read_imm8(gb);
            cycles = 12;
        } else {
            ++gb->pc;
            cycles = 8;
        }
        break;
    case LD_HL_U16:
        gb->hl.word = gb_read_imm16(gb);
        cycles = 12;
        break;
    case LD_MPHL_A:
        gb_write_u8(gb, gb->hl.word++, gb->a);
        cycles = 8;
        break;
    case INC_HL:
        ++gb->hl.word;
        cycles = 8;
        break;
    case INC_H:
        ++gb->hl.byte.h;
        gb->flags.z = !gb->hl.byte.h;
        gb->flags.n = 0;
        gb->flags.h = !(gb->hl.byte.h & 0x0F);
        cycles = 4;
        break;
    case DEC_H:
        --gb->hl.byte.h;
        gb->flags.z = !gb->hl.byte.h;
        gb->flags.n = 1;
        gb->flags.h = (gb->hl.byte.h & 0x0F) == 0x0F;
        cycles = 4;
        break;
    case LD_H_U8:
        gb->hl.byte.h = gb_read_imm8(gb);
        cycles = 8;
        break;
    case DAA: {
        u16 result = gb->a;
        if (gb->flags.n) {
            if (gb->flags.h)
                result -= 0x06;
            if (gb->flags.c) {
                result -= 0x60;
                gb->flags.c = 1;
            }
        } else {
            if (gb->flags.h || (gb->a & 0x0F) > 9)
                result += 0x06;
            if (gb->flags.c || gb->a > 0x99) {
                result += 0x60;
                gb->flags.c = 1;
            }
        }
        gb->a = result;
        gb->flags.z = !gb->a;
        gb->flags.h = 0;
        cycles = 4;
        break;
    }
    case JR_Z_S8:
        if (gb->flags.z) {
            gb->pc += (s8)gb_read_imm8(gb);
            cycles = 12;
        } else {
            ++gb->pc;
            cycles = 8;
        }
        break;
    case ADD_HL_HL:
        gb_add_hl(gb, gb->hl.word);
        cycles = 8;
        break;
    case LD_A_MPHL:
        gb->a = gb_read_u8(gb, gb->hl.word++);
        cycles = 8;
        break;
    case DEC_HL:
        --gb->hl.word;
        cycles = 8;
        break;
    case INC_L:
        ++gb->hl.byte.l;
        gb->flags.z = !gb->hl.byte.l;
        gb->flags.n = 0;
        gb->flags.h = !(gb->hl.byte.l & 0x0F);
        cycles = 4;
        break;
    case DEC_L:
        --gb->hl.byte.l;
        gb->flags.z = !gb->hl.byte.l;
        gb->flags.n = 1;
        gb->flags.h = (gb->hl.byte.l & 0x0F) == 0x0F;
        cycles = 4;
        break;
    case LD_L_U8:
        gb->hl.byte.l = gb_read_imm8(gb);
        cycles = 8;
        break;
    case CPL:
        gb->a = ~gb->a;
        gb->flags.n = 1;
        gb->flags.h = 1;
        cycles = 4;
        break;
    case JR_NC_S8:
        if (!gb->flags.c) {
            gb->pc += (s8)gb_read_imm8(gb);
            cycles = 12;
        } else {
            ++gb->pc;
            cycles = 8;
        }
        break;
    case LD_SP_U16:
        gb->sp = gb_read_imm16(gb);
        cycles = 12;
        break;
    case LD_MMHL_A:
        gb_write_u8(gb, gb->hl.word--, gb->a);
        cycles = 8;
        break;
    case INC_SP:
        ++gb->sp;
        cycles = 8;
        break;
    case INC_MHL: {
        u8 value = gb_read_u8(gb, gb->hl.word) + 1;
        gb_write_u8(gb, gb->hl.word, value);
        gb->flags.z = !value;
        gb->flags.n = 0;
        gb->flags.h = !(value & 0x0F);
        cycles = 12;
        break;
    }
    case DEC_MHL: {
        u8 value = gb_read_u8(gb, gb->hl.word) - 1;
        gb_write_u8(gb, gb->hl.word, value);
        gb->flags.z = !value;
        gb->flags.n = 0;
        gb->flags.h = !(value & 0x0F);
        cycles = 12;
        break;
    }
    case LD_MHL_U8:
        gb_write_u8(gb, gb->hl.word, gb_read_imm8(gb));
        cycles = 12;
        break;
    case SCF:
        gb->flags.c = 1;
        gb->flags.h = 0;
        gb->flags.n = 0;
        cycles = 4;
        break;
    case JR_C_S8:
        if (gb->flags.c) {
            gb->pc += (s8)gb_read_imm8(gb);
            cycles = 12;
        } else {
            ++gb->pc;
            cycles = 8;
        }
        break;
    case ADD_HL_SP:
        gb_add_hl(gb, gb->sp);
        cycles = 8;
        break;
    case LD_A_MMHL:
        gb->a = gb_read_u8(gb, gb->hl.word--);
        cycles = 8;
        break;
    case DEC_SP:
        --gb->sp;
        cycles = 8;
        break;
    case INC_A:
        ++gb->a;
        gb->flags.z = !gb->a;
        gb->flags.n = 0;
        gb->flags.h = !(gb->a & 0x0F);
        cycles = 4;
        break;
    case DEC_A:
        --gb->a;
        gb->flags.z = !gb->a;
        gb->flags.n = 1;
        gb->flags.h = (gb->a & 0x0F) == 0x0F;
        cycles = 4;
        break;
    case LD_A_U8:
        gb->a = gb_read_imm8(gb);
        cycles = 8;
        break;
    case CCF:
        gb->flags.c = ~gb->flags.c;
        gb->flags.h = 0;
        gb->flags.n = 0;
        cycles = 4;
        break;
    case LD_B_B:
        cycles = 4;
        break;
    case LD_B_C:
        gb->bc.byte.b = gb->bc.byte.c;
        cycles = 4;
        break;
    case LD_B_D:
        gb->bc.byte.b = gb->de.byte.d;
        cycles = 4;
        break;
    case LD_B_E:
        gb->bc.byte.b = gb->de.byte.e;
        cycles = 4;
        break;
    case LD_B_H:
        gb->bc.byte.b = gb->hl.byte.h;
        cycles = 4;
        break;
    case LD_B_L:
        gb->bc.byte.b = gb->hl.byte.l;
        cycles = 4;
        break;
    case LD_B_MHL:
        gb->bc.byte.b = gb_read_u8(gb, gb->hl.word);
        cycles = 8;
        break;
    case LD_B_A:
        gb->bc.byte.b = gb->a;
        cycles = 4;
        break;
    case LD_C_B:
        gb->bc.byte.c = gb->bc.byte.b;
        cycles = 4;
        break;
    case LD_C_C:
        cycles = 4;
        break;
    case LD_C_D:
        gb->bc.byte.c = gb->de.byte.d;
        cycles = 4;
        break;
    case LD_C_E:
        gb->bc.byte.c = gb->de.byte.e;
        cycles = 4;
        break;
    case LD_C_H:
        gb->bc.byte.c = gb->hl.byte.h;
        cycles = 4;
        break;
    case LD_C_L:
        gb->bc.byte.c = gb->hl.byte.l;
        cycles = 4;
        break;
    case LD_C_MHL:
        gb->bc.byte.c = gb_read_u8(gb, gb->hl.word);
        cycles = 8;
        break;
    case LD_C_A:
        gb->bc.byte.c = gb->a;
        cycles = 4;
        break;
    case LD_D_B:
        gb->de.byte.d = gb->bc.byte.b;
        cycles = 4;
        break;
    case LD_D_C:
        gb->de.byte.d = gb->bc.byte.c;
        cycles = 4;
        break;
    case LD_D_D:
        cycles = 4;
        break;
    case LD_D_E:
        gb->de.byte.d = gb->de.byte.e;
        cycles = 4;
        break;
    case LD_D_H:
        gb->de.byte.d = gb->hl.byte.h;
        cycles = 4;
        break;
    case LD_D_L:
        gb->de.byte.d = gb->hl.byte.l;
        cycles = 4;
        break;
    case LD_D_MHL:
        gb->de.byte.d = gb_read_u8(gb, gb->hl.word);
        cycles = 8;
        break;
    case LD_D_A:
        gb->de.byte.d = gb->a;
        cycles = 4;
        break;
    case LD_E_B:
        gb->de.byte.e = gb->bc.byte.b;
        cycles = 4;
        break;
    case LD_E_C:
        gb->de.byte.e = gb->bc.byte.c;
        cycles = 4;
        break;
    case LD_E_D:
        gb->de.byte.e = gb->de.byte.d;
        cycles = 4;
        break;
    case LD_E_E:
        cycles = 4;
        break;
    case LD_E_H:
        gb->de.byte.e = gb->hl.byte.h;
        cycles = 4;
        break;
    case LD_E_L:
        gb->de.byte.e = gb->hl.byte.l;
        cycles = 4;
        break;
    case LD_E_MHL:
        gb->de.byte.e = gb_read_u8(gb, gb->hl.word);
        cycles = 8;
        break;
    case LD_E_A:
        gb->de.byte.e = gb->a;
        cycles = 4;
        break;
    case LD_H_B:
        gb->hl.byte.h = gb->bc.byte.b;
        cycles = 4;
        break;
    case LD_H_C:
        gb->hl.byte.h = gb->bc.byte.c;
        cycles = 4;
        break;
    case LD_H_D:
        gb->hl.byte.h = gb->de.byte.d;
        cycles = 4;
        break;
    case LD_H_E:
        gb->hl.byte.h = gb->de.byte.e;
        cycles = 4;
        break;
    case LD_H_H:
        cycles = 4;
        break;
    case LD_H_L:
        gb->hl.byte.h = gb->hl.byte.l;
        cycles = 4;
        break;
    case LD_H_MHL:
        gb->hl.byte.h = gb_read_u8(gb, gb->hl.word);
        cycles = 8;
        break;
    case LD_H_A:
        gb->hl.byte.h = gb->a;
        cycles = 4;
        break;
    case LD_L_B:
        gb->hl.byte.l = gb->bc.byte.b;
        cycles = 4;
        break;
    case LD_L_C:
        gb->hl.byte.l = gb->bc.byte.c;
        cycles = 4;
        break;
    case LD_L_D:
        gb->hl.byte.l = gb->de.byte.d;
        cycles = 4;
        break;
    case LD_L_E:
        gb->hl.byte.l = gb->de.byte.e;
        cycles = 4;
        break;
    case LD_L_H:
        gb->hl.byte.l = gb->hl.byte.h;
        cycles = 4;
        break;
    case LD_L_L:
        cycles = 4;
        break;
    case LD_L_MHL:
        gb->hl.byte.l = gb_read_u8(gb, gb->hl.word);
        cycles = 8;
        break;
    case LD_L_A:
        gb->hl.byte.l = gb->a;
        cycles = 4;
        break;
    case LD_MHL_B:
        gb_write_u8(gb, gb->hl.word, gb->bc.byte.b);
        cycles = 8;
        break;
    case LD_MHL_C:
        gb_write_u8(gb, gb->hl.word, gb->bc.byte.c);
        cycles = 8;
        break;
    case LD_MHL_D:
        gb_write_u8(gb, gb->hl.word, gb->de.byte.d);
        cycles = 8;
        break;
    case LD_MHL_E:
        gb_write_u8(gb, gb->hl.word, gb->de.byte.e);
        cycles = 8;
        break;
    case LD_MHL_H:
        gb_write_u8(gb, gb->hl.word, gb->hl.byte.h);
        cycles = 8;
        break;
    case LD_MHL_L:
        gb_write_u8(gb, gb->hl.word, gb->hl.byte.l);
        cycles = 8;
        break;
    case HALT:
        gb->halted = 1;
        cycles = 4;
        break;
    case LD_MHL_A:
        gb_write_u8(gb, gb->hl.word, gb->a);
        cycles = 8;
        break;
    case LD_A_B:
        gb->a = gb->bc.byte.b;
        cycles = 4;
        break;
    case LD_A_C:
        gb->a = gb->bc.byte.c;
        cycles = 4;
        break;
    case LD_A_D:
        gb->a = gb->de.byte.d;
        cycles = 4;
        break;
    case LD_A_E:
        gb->a = gb->de.byte.e;
        cycles = 4;
        break;
    case LD_A_H:
        gb->a = gb->hl.byte.h;
        cycles = 4;
        break;
    case LD_A_L:
        gb->a = gb->hl.byte.l;
        cycles = 4;
        break;
    case LD_A_MHL:
        gb->a = gb_read_u8(gb, gb->hl.word);
        cycles = 8;
        break;
    case LD_A_A:
        cycles = 4;
        break;
    case ADD_B:
        gb_add(gb, gb->bc.byte.b);
        cycles = 4;
        break;
    case ADD_C:
        gb_add(gb, gb->bc.byte.c);
        cycles = 4;
        break;
    case ADD_D:
        gb_add(gb, gb->de.byte.d);
        cycles = 4;
        break;
    case ADD_E:
        gb_add(gb, gb->de.byte.e);
        cycles = 4;
        break;
    case ADD_H:
        gb_add(gb, gb->hl.byte.h);
        cycles = 4;
        break;
    case ADD_L:
        gb_add(gb, gb->hl.byte.l);
        cycles = 4;
        break;
    case ADD_MHL:
        gb_add(gb, gb_read_u8(gb, gb->hl.word));
        cycles = 8;
        break;
    case ADD_A:
        gb_add(gb, gb->a);
        cycles = 4;
        break;
    case ADC_B:
        gb_adc(gb, gb->bc.byte.b);
        cycles = 4;
        break;
    case ADC_C:
        gb_adc(gb, gb->bc.byte.c);
        cycles = 4;
        break;
    case ADC_D:
        gb_adc(gb, gb->de.byte.d);
        cycles = 4;
        break;
    case ADC_E:
        gb_adc(gb, gb->de.byte.e);
        cycles = 4;
        break;
    case ADC_H:
        gb_adc(gb, gb->hl.byte.h);
        cycles = 4;
        break;
    case ADC_L:
        gb_adc(gb, gb->hl.byte.l);
        cycles = 4;
        break;
    case ADC_MHL:
        gb_adc(gb, gb_read_u8(gb, gb->hl.word));
        cycles = 8;
        break;
    case ADC_A:
        gb_adc(gb, gb->a);
        cycles = 4;
        break;
    case SUB_B:
        gb_sub(gb, gb->bc.byte.b);
        cycles = 4;
        break;
    case SUB_C:
        gb_sub(gb, gb->bc.byte.c);
        cycles = 4;
        break;
    case SUB_D:
        gb_sub(gb, gb->de.byte.d);
        cycles = 4;
        break;
    case SUB_E:
        gb_sub(gb, gb->de.byte.e);
        cycles = 4;
        break;
    case SUB_H:
        gb_sub(gb, gb->hl.byte.h);
        cycles = 4;
        break;
    case SUB_L:
        gb_sub(gb, gb->hl.byte.l);
        cycles = 4;
        break;
    case SUB_MHL:
        gb_sub(gb, gb_read_u8(gb, gb->hl.word));
        cycles = 8;
        break;
    case SUB_A:
        gb_sub(gb, gb->a);
        cycles = 4;
        break;
    case SBC_B:
        gb_sbc(gb, gb->bc.byte.b);
        cycles = 4;
        break;
    case SBC_C:
        gb_sbc(gb, gb->bc.byte.c);
        cycles = 4;
        break;
    case SBC_D:
        gb_sbc(gb, gb->de.byte.d);
        cycles = 4;
        break;
    case SBC_E:
        gb_sbc(gb, gb->de.byte.e);
        cycles = 4;
        break;
    case SBC_H:
        gb_sbc(gb, gb->hl.byte.h);
        cycles = 4;
        break;
    case SBC_L:
        gb_sbc(gb, gb->hl.byte.l);
        cycles = 4;
        break;
    case SBC_MHL:
        gb_sbc(gb, gb_read_u8(gb, gb->hl.word));
        cycles = 8;
        break;
    case SBC_A:
        gb_sbc(gb, gb->a);
        cycles = 4;
        break;
    case AND_B:
        gb_and(gb, gb->bc.byte.b);
        cycles = 4;
        break;
    case AND_C:
        gb_and(gb, gb->bc.byte.c);
        cycles = 4;
        break;
    case AND_D:
        gb_and(gb, gb->de.byte.d);
        cycles = 4;
        break;
    case AND_E:
        gb_and(gb, gb->de.byte.e);
        cycles = 4;
        break;
    case AND_H:
        gb_and(gb, gb->hl.byte.h);
        cycles = 4;
        break;
    case AND_L:
        gb_and(gb, gb->hl.byte.l);
        cycles = 4;
        break;
    case AND_MHL:
        gb_and(gb, gb_read_u8(gb, gb->hl.word));
        cycles = 8;
        break;
    case AND_A:
        gb_and(gb, gb->a);
        cycles = 4;
        break;
    case XOR_B:
        gb_xor(gb, gb->bc.byte.b);
        cycles = 4;
        break;
    case XOR_C:
        gb_xor(gb, gb->bc.byte.c);
        cycles = 4;
        break;
    case XOR_D:
        gb_xor(gb, gb->de.byte.d);
        cycles = 4;
        break;
    case XOR_E:
        gb_xor(gb, gb->de.byte.e);
        cycles = 4;
        break;
    case XOR_H:
        gb_xor(gb, gb->hl.byte.h);
        cycles = 4;
        break;
    case XOR_L:
        gb_xor(gb, gb->hl.byte.l);
        cycles = 4;
        break;
    case XOR_MHL:
        gb_xor(gb, gb_read_u8(gb, gb->hl.word));
        cycles = 8;
        break;
    case XOR_A:
        gb_xor(gb, gb->a);
        cycles = 4;
        break;
    case OR_B:
        gb_or(gb, gb->bc.byte.b);
        cycles = 4;
        break;
    case OR_C:
        gb_or(gb, gb->bc.byte.c);
        cycles = 4;
        break;
    case OR_D:
        gb_or(gb, gb->de.byte.d);
        cycles = 4;
        break;
    case OR_E:
        gb_or(gb, gb->de.byte.e);
        cycles = 4;
        break;
    case OR_H:
        gb_or(gb, gb->hl.byte.h);
        cycles = 4;
        break;
    case OR_L:
        gb_or(gb, gb->hl.byte.l);
        cycles = 4;
        break;
    case OR_MHL:
        gb_or(gb, gb_read_u8(gb, gb->hl.word));
        cycles = 8;
        break;
    case OR_A:
        gb_or(gb, gb->a);
        cycles = 4;
        break;
    case CP_B:
        gb_cp(gb, gb->bc.byte.b);
        cycles = 4;
        break;
    case CP_C:
        gb_cp(gb, gb->bc.byte.c);
        cycles = 4;
        break;
    case CP_D:
        gb_cp(gb, gb->de.byte.d);
        cycles = 4;
        break;
    case CP_E:
        gb_cp(gb, gb->de.byte.e);
        cycles = 4;
        break;
    case CP_H:
        gb_cp(gb, gb->hl.byte.h);
        cycles = 4;
        break;
    case CP_L:
        gb_cp(gb, gb->hl.byte.l);
        cycles = 4;
        break;
    case CP_MHL:
        gb_cp(gb, gb_read_u8(gb, gb->hl.word));
        cycles = 8;
        break;
    case CP_A:
        gb_cp(gb, gb->a);
        cycles = 4;
        break;
    case RET_NZ:
        if (!gb->flags.z) {
            gb_ret(gb);
            cycles = 20;
        } else {
            cycles = 8;
        }
        break;
    case POP_BC:
        gb->bc.word = gb_pop(gb);
        cycles = 12;
        break;
    case JP_NZ_U16:
        if (!gb->flags.z) {
            gb->pc = gb_read_imm16(gb);
            cycles = 16;
        } else {
            gb->pc += 2;
            cycles = 12;
        }
        break;
    case JP_U16:
        gb->pc = gb_read_imm16(gb);
        cycles = 16;
        break;
    case CALL_NZ_U16:
        if (!gb->flags.z) {
            gb_call(gb, gb_read_imm16(gb));
            cycles = 24;
        } else {
            gb->pc += 2;
            cycles = 12;
        }
        break;
    case PUSH_BC:
        gb_push(gb, gb->bc.word);
        cycles = 16;
        break;
    case ADD_U8:
        gb_add(gb, gb_read_imm8(gb));
        cycles = 8;
        break;
    case RST_0X00:
        gb_call(gb, 0x00);
        cycles = 16;
        break;
    case RET_Z:
        if (gb->flags.z) {
            gb_ret(gb);
            cycles = 20;
        } else {
            cycles = 8;
        }
        break;
    case RET:
        gb_ret(gb);
        cycles = 16;
        break;
    case JP_Z_U16:
        if (gb->flags.z) {
            gb->pc = gb_read_imm16(gb);
            cycles = 16;
        } else {
            gb->pc += 2;
            cycles = 12;
        }
        break;
    case PREFIX:
        switch (gb_read_imm8(gb)) {
        case RLC_B:
            gb->bc.byte.b = gb_rlc(gb, gb->bc.byte.b);
            cycles = 8;
            break;
        case RLC_C:
            gb->bc.byte.c = gb_rlc(gb, gb->bc.byte.c);
            cycles = 8;
            break;
        case RLC_D:
            gb->de.byte.d = gb_rlc(gb, gb->de.byte.d);
            cycles = 8;
            break;
        case RLC_E:
            gb->de.byte.e = gb_rlc(gb, gb->de.byte.e);
            cycles = 8;
            break;
        case RLC_H:
            gb->hl.byte.h = gb_rlc(gb, gb->hl.byte.h);
            cycles = 8;
            break;
        case RLC_L:
            gb->hl.byte.l = gb_rlc(gb, gb->hl.byte.l);
            cycles = 8;
            break;
        case RLC_MHL:
            gb_write_u8(gb, gb->hl.word, gb_rlc(gb, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case RLC_A:
            gb->a = gb_rlc(gb, gb->a);
            cycles = 8;
            break;
        case RRC_B:
            gb->bc.byte.b = gb_rrc(gb, gb->bc.byte.b);
            cycles = 8;
            break;
        case RRC_C:
            gb->bc.byte.c = gb_rrc(gb, gb->bc.byte.c);
            cycles = 8;
            break;
        case RRC_D:
            gb->de.byte.d = gb_rrc(gb, gb->de.byte.d);
            cycles = 8;
            break;
        case RRC_E:
            gb->de.byte.e = gb_rrc(gb, gb->de.byte.e);
            cycles = 8;
            break;
        case RRC_H:
            gb->hl.byte.h = gb_rrc(gb, gb->hl.byte.h);
            cycles = 8;
            break;
        case RRC_L:
            gb->hl.byte.l = gb_rrc(gb, gb->hl.byte.l);
            cycles = 8;
            break;
        case RRC_MHL:
            gb_write_u8(gb, gb->hl.word, gb_rrc(gb, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case RRC_A:
            gb->a = gb_rrc(gb, gb->a);
            cycles = 8;
            break;
        case RL_B:
            gb->bc.byte.b = gb_rl(gb, gb->bc.byte.b);
            cycles = 8;
            break;
        case RL_C:
            gb->bc.byte.c = gb_rl(gb, gb->bc.byte.c);
            cycles = 8;
            break;
        case RL_D:
            gb->de.byte.d = gb_rl(gb, gb->de.byte.d);
            cycles = 8;
            break;
        case RL_E:
            gb->de.byte.e = gb_rl(gb, gb->de.byte.e);
            cycles = 8;
            break;
        case RL_H:
            gb->hl.byte.h = gb_rl(gb, gb->hl.byte.h);
            cycles = 8;
            break;
        case RL_L:
            gb->hl.byte.l = gb_rl(gb, gb->hl.byte.l);
            cycles = 8;
            break;
        case RL_MHL:
            gb_write_u8(gb, gb->hl.word, gb_rl(gb, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case RL_A:
            gb->a = gb_rl(gb, gb->a);
            cycles = 8;
            break;
        case RR_B:
            gb->bc.byte.b = gb_rr(gb, gb->bc.byte.b);
            cycles = 8;
            break;
        case RR_C:
            gb->bc.byte.c = gb_rr(gb, gb->bc.byte.c);
            cycles = 8;
            break;
        case RR_D:
            gb->de.byte.d = gb_rr(gb, gb->de.byte.d);
            cycles = 8;
            break;
        case RR_E:
            gb->de.byte.e = gb_rr(gb, gb->de.byte.e);
            cycles = 8;
            break;
        case RR_H:
            gb->hl.byte.h = gb_rr(gb, gb->hl.byte.h);
            cycles = 8;
            break;
        case RR_L:
            gb->hl.byte.l = gb_rr(gb, gb->hl.byte.l);
            cycles = 8;
            break;
        case RR_MHL:
            gb_write_u8(gb, gb->hl.word, gb_rr(gb, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case RR_A:
            gb->a = gb_rr(gb, gb->a);
            cycles = 8;
            break;
        case SLA_B:
            gb->bc.byte.b = gb_sla(gb, gb->bc.byte.b);
            cycles = 8;
            break;
        case SLA_C:
            gb->bc.byte.c = gb_sla(gb, gb->bc.byte.c);
            cycles = 8;
            break;
        case SLA_D:
            gb->de.byte.d = gb_sla(gb, gb->de.byte.d);
            cycles = 8;
            break;
        case SLA_E:
            gb->de.byte.e = gb_sla(gb, gb->de.byte.e);
            cycles = 8;
            break;
        case SLA_H:
            gb->hl.byte.h = gb_sla(gb, gb->hl.byte.h);
            cycles = 8;
            break;
        case SLA_L:
            gb->hl.byte.l = gb_sla(gb, gb->hl.byte.l);
            cycles = 8;
            break;
        case SLA_MHL:
            gb_write_u8(gb, gb->hl.word, gb_sla(gb, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case SLA_A:
            gb->a = gb_sla(gb, gb->a);
            cycles = 8;
            break;
        case SRA_B:
            gb->bc.byte.b = gb_sra(gb, gb->bc.byte.b);
            cycles = 8;
            break;
        case SRA_C:
            gb->bc.byte.c = gb_sra(gb, gb->bc.byte.c);
            cycles = 8;
            break;
        case SRA_D:
            gb->de.byte.d = gb_sra(gb, gb->de.byte.d);
            cycles = 8;
            break;
        case SRA_E:
            gb->de.byte.e = gb_sra(gb, gb->de.byte.e);
            cycles = 8;
            break;
        case SRA_H:
            gb->hl.byte.h = gb_sra(gb, gb->hl.byte.h);
            cycles = 8;
            break;
        case SRA_L:
            gb->hl.byte.l = gb_sra(gb, gb->hl.byte.l);
            cycles = 8;
            break;
        case SRA_MHL:
            gb_write_u8(gb, gb->hl.word, gb_sra(gb, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case SRA_A:
            gb->a = gb_sra(gb, gb->a);
            cycles = 8;
            break;
        case SWAP_B:
            gb->bc.byte.b = gb_swap(gb, gb->bc.byte.b);
            cycles = 8;
            break;
        case SWAP_C:
            gb->bc.byte.c = gb_swap(gb, gb->bc.byte.c);
            cycles = 8;
            break;
        case SWAP_D:
            gb->de.byte.d = gb_swap(gb, gb->de.byte.d);
            cycles = 8;
            break;
        case SWAP_E:
            gb->de.byte.e = gb_swap(gb, gb->de.byte.e);
            cycles = 8;
            break;
        case SWAP_H:
            gb->hl.byte.h = gb_swap(gb, gb->hl.byte.h);
            cycles = 8;
            break;
        case SWAP_L:
            gb->hl.byte.l = gb_swap(gb, gb->hl.byte.l);
            cycles = 8;
            break;
        case SWAP_MHL:
            gb_write_u8(gb, gb->hl.word, gb_swap(gb, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case SWAP_A:
            gb->a = gb_swap(gb, gb->a);
            cycles = 8;
            break;
        case SRL_B:
            gb->bc.byte.b = gb_srl(gb, gb->bc.byte.b);
            cycles = 8;
            break;
        case SRL_C:
            gb->bc.byte.c = gb_srl(gb, gb->bc.byte.c);
            cycles = 8;
            break;
        case SRL_D:
            gb->de.byte.d = gb_srl(gb, gb->de.byte.d);
            cycles = 8;
            break;
        case SRL_E:
            gb->de.byte.e = gb_srl(gb, gb->de.byte.e);
            cycles = 8;
            break;
        case SRL_H:
            gb->hl.byte.h = gb_srl(gb, gb->hl.byte.h);
            cycles = 8;
            break;
        case SRL_L:
            gb->hl.byte.l = gb_srl(gb, gb->hl.byte.l);
            cycles = 8;
            break;
        case SRL_MHL:
            gb_write_u8(gb, gb->hl.word, gb_srl(gb, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case SRL_A:
            gb->a = gb_srl(gb, gb->a);
            cycles = 8;
            break;
        case BIT_0_B:
            gb_bit(gb, 0, gb->bc.byte.b);
            cycles = 8;
            break;
        case BIT_0_C:
            gb_bit(gb, 0, gb->bc.byte.c);
            cycles = 8;
            break;
        case BIT_0_D:
            gb_bit(gb, 0, gb->de.byte.d);
            cycles = 8;
            break;
        case BIT_0_E:
            gb_bit(gb, 0, gb->de.byte.e);
            cycles = 8;
            break;
        case BIT_0_H:
            gb_bit(gb, 0, gb->hl.byte.h);
            cycles = 8;
            break;
        case BIT_0_L:
            gb_bit(gb, 0, gb->hl.byte.l);
            cycles = 8;
            break;
        case BIT_0_MHL:
            gb_bit(gb, 0, gb_read_u8(gb, gb->hl.word));
            cycles = 16;
            break;
        case BIT_0_A:
            gb_bit(gb, 0, gb->a);
            cycles = 8;
            break;
        case BIT_1_B:
            gb_bit(gb, 1, gb->bc.byte.b);
            cycles = 8;
            break;
        case BIT_1_C:
            gb_bit(gb, 1, gb->bc.byte.c);
            cycles = 8;
            break;
        case BIT_1_D:
            gb_bit(gb, 1, gb->de.byte.d);
            cycles = 8;
            break;
        case BIT_1_E:
            gb_bit(gb, 1, gb->de.byte.e);
            cycles = 8;
            break;
        case BIT_1_H:
            gb_bit(gb, 1, gb->hl.byte.h);
            cycles = 8;
            break;
        case BIT_1_L:
            gb_bit(gb, 1, gb->hl.byte.l);
            cycles = 8;
            break;
        case BIT_1_MHL:
            gb_bit(gb, 1, gb_read_u8(gb, gb->hl.word));
            cycles = 16;
            break;
        case BIT_1_A:
            gb_bit(gb, 1, gb->a);
            cycles = 8;
            break;
        case BIT_2_B:
            gb_bit(gb, 2, gb->bc.byte.b);
            cycles = 8;
            break;
        case BIT_2_C:
            gb_bit(gb, 2, gb->bc.byte.c);
            cycles = 8;
            break;
        case BIT_2_D:
            gb_bit(gb, 2, gb->de.byte.d);
            cycles = 8;
            break;
        case BIT_2_E:
            gb_bit(gb, 2, gb->de.byte.e);
            cycles = 8;
            break;
        case BIT_2_H:
            gb_bit(gb, 2, gb->hl.byte.h);
            cycles = 8;
            break;
        case BIT_2_L:
            gb_bit(gb, 2, gb->hl.byte.l);
            cycles = 8;
            break;
        case BIT_2_MHL:
            gb_bit(gb, 2, gb_read_u8(gb, gb->hl.word));
            cycles = 16;
            break;
        case BIT_2_A:
            gb_bit(gb, 2, gb->a);
            cycles = 8;
            break;
        case BIT_3_B:
            gb_bit(gb, 3, gb->bc.byte.b);
            cycles = 8;
            break;
        case BIT_3_C:
            gb_bit(gb, 3, gb->bc.byte.c);
            cycles = 8;
            break;
        case BIT_3_D:
            gb_bit(gb, 3, gb->de.byte.d);
            cycles = 8;
            break;
        case BIT_3_E:
            gb_bit(gb, 3, gb->de.byte.e);
            cycles = 8;
            break;
        case BIT_3_H:
            gb_bit(gb, 3, gb->hl.byte.h);
            cycles = 8;
            break;
        case BIT_3_L:
            gb_bit(gb, 3, gb->hl.byte.l);
            cycles = 8;
            break;
        case BIT_3_MHL:
            gb_bit(gb, 3, gb_read_u8(gb, gb->hl.word));
            cycles = 16;
            break;
        case BIT_3_A:
            gb_bit(gb, 3, gb->a);
            cycles = 8;
            break;
        case BIT_4_B:
            gb_bit(gb, 4, gb->bc.byte.b);
            cycles = 8;
            break;
        case BIT_4_C:
            gb_bit(gb, 4, gb->bc.byte.c);
            cycles = 8;
            break;
        case BIT_4_D:
            gb_bit(gb, 4, gb->de.byte.d);
            cycles = 8;
            break;
        case BIT_4_E:
            gb_bit(gb, 4, gb->de.byte.e);
            cycles = 8;
            break;
        case BIT_4_H:
            gb_bit(gb, 4, gb->hl.byte.h);
            cycles = 8;
            break;
        case BIT_4_L:
            gb_bit(gb, 4, gb->hl.byte.l);
            cycles = 8;
            break;
        case BIT_4_MHL:
            gb_bit(gb, 4, gb_read_u8(gb, gb->hl.word));
            cycles = 16;
            break;
        case BIT_4_A:
            gb_bit(gb, 4, gb->a);
            cycles = 8;
            break;
        case BIT_5_B:
            gb_bit(gb, 5, gb->bc.byte.b);
            cycles = 8;
            break;
        case BIT_5_C:
            gb_bit(gb, 5, gb->bc.byte.c);
            cycles = 8;
            break;
        case BIT_5_D:
            gb_bit(gb, 5, gb->de.byte.d);
            cycles = 8;
            break;
        case BIT_5_E:
            gb_bit(gb, 5, gb->de.byte.e);
            cycles = 8;
            break;
        case BIT_5_H:
            gb_bit(gb, 5, gb->hl.byte.h);
            cycles = 8;
            break;
        case BIT_5_L:
            gb_bit(gb, 5, gb->hl.byte.l);
            cycles = 8;
            break;
        case BIT_5_MHL:
            gb_bit(gb, 5, gb_read_u8(gb, gb->hl.word));
            cycles = 16;
            break;
        case BIT_5_A:
            gb_bit(gb, 5, gb->a);
            cycles = 8;
            break;
        case BIT_6_B:
            gb_bit(gb, 6, gb->bc.byte.b);
            cycles = 8;
            break;
        case BIT_6_C:
            gb_bit(gb, 6, gb->bc.byte.c);
            cycles = 8;
            break;
        case BIT_6_D:
            gb_bit(gb, 6, gb->de.byte.d);
            cycles = 8;
            break;
        case BIT_6_E:
            gb_bit(gb, 6, gb->de.byte.e);
            cycles = 8;
            break;
        case BIT_6_H:
            gb_bit(gb, 6, gb->hl.byte.h);
            cycles = 8;
            break;
        case BIT_6_L:
            gb_bit(gb, 6, gb->hl.byte.l);
            cycles = 8;
            break;
        case BIT_6_MHL:
            gb_bit(gb, 6, gb_read_u8(gb, gb->hl.word));
            cycles = 16;
            break;
        case BIT_6_A:
            gb_bit(gb, 6, gb->a);
            cycles = 8;
            break;
        case BIT_7_B:
            gb_bit(gb, 7, gb->bc.byte.b);
            cycles = 8;
            break;
        case BIT_7_C:
            gb_bit(gb, 7, gb->bc.byte.c);
            cycles = 8;
            break;
        case BIT_7_D:
            gb_bit(gb, 7, gb->de.byte.d);
            cycles = 8;
            break;
        case BIT_7_E:
            gb_bit(gb, 7, gb->de.byte.e);
            cycles = 8;
            break;
        case BIT_7_H:
            gb_bit(gb, 7, gb->hl.byte.h);
            cycles = 8;
            break;
        case BIT_7_L:
            gb_bit(gb, 7, gb->hl.byte.l);
            cycles = 8;
            break;
        case BIT_7_MHL:
            gb_bit(gb, 7, gb_read_u8(gb, gb->hl.word));
            cycles = 16;
            break;
        case BIT_7_A:
            gb_bit(gb, 7, gb->a);
            cycles = 8;
            break;
        case RES_0_B:
            gb->bc.byte.b = gb_res(0, gb->bc.byte.b);
            cycles = 8;
            break;
        case RES_0_C:
            gb->bc.byte.c = gb_res(0, gb->bc.byte.c);
            cycles = 8;
            break;
        case RES_0_D:
            gb->de.byte.d = gb_res(0, gb->de.byte.d);
            cycles = 8;
            break;
        case RES_0_E:
            gb->de.byte.e = gb_res(0, gb->de.byte.e);
            cycles = 8;
            break;
        case RES_0_H:
            gb->hl.byte.h = gb_res(0, gb->hl.byte.h);
            cycles = 8;
            break;
        case RES_0_L:
            gb->hl.byte.l = gb_res(0, gb->hl.byte.l);
            cycles = 8;
            break;
        case RES_0_MHL:
            gb_write_u8(gb, gb->hl.word, gb_res(0, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case RES_0_A:
            gb->a = gb_res(0, gb->a);
            cycles = 8;
            break;
        case RES_1_B:
            gb->bc.byte.b = gb_res(1, gb->bc.byte.b);
            cycles = 8;
            break;
        case RES_1_C:
            gb->bc.byte.c = gb_res(1, gb->bc.byte.c);
            cycles = 8;
            break;
        case RES_1_D:
            gb->de.byte.d = gb_res(1, gb->de.byte.d);
            cycles = 8;
            break;
        case RES_1_E:
            gb->de.byte.e = gb_res(1, gb->de.byte.e);
            cycles = 8;
            break;
        case RES_1_H:
            gb->hl.byte.h = gb_res(1, gb->hl.byte.h);
            cycles = 8;
            break;
        case RES_1_L:
            gb->hl.byte.l = gb_res(1, gb->hl.byte.l);
            cycles = 8;
            break;
        case RES_1_MHL:
            gb_write_u8(gb, gb->hl.word, gb_res(1, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case RES_1_A:
            gb->a = gb_res(1, gb->a);
            cycles = 8;
            break;
        case RES_2_B:
            gb->bc.byte.b = gb_res(2, gb->bc.byte.b);
            cycles = 8;
            break;
        case RES_2_C:
            gb->bc.byte.c = gb_res(2, gb->bc.byte.c);
            cycles = 8;
            break;
        case RES_2_D:
            gb->de.byte.d = gb_res(2, gb->de.byte.d);
            cycles = 8;
            break;
        case RES_2_E:
            gb->de.byte.e = gb_res(2, gb->de.byte.e);
            cycles = 8;
            break;
        case RES_2_H:
            gb->hl.byte.h = gb_res(2, gb->hl.byte.h);
            cycles = 8;
            break;
        case RES_2_L:
            gb->hl.byte.l = gb_res(2, gb->hl.byte.l);
            cycles = 8;
            break;
        case RES_2_MHL:
            gb_write_u8(gb, gb->hl.word, gb_res(2, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case RES_2_A:
            gb->a = gb_res(2, gb->a);
            cycles = 8;
            break;
        case RES_3_B:
            gb->bc.byte.b = gb_res(3, gb->bc.byte.b);
            cycles = 8;
            break;
        case RES_3_C:
            gb->bc.byte.c = gb_res(3, gb->bc.byte.c);
            cycles = 8;
            break;
        case RES_3_D:
            gb->de.byte.d = gb_res(3, gb->de.byte.d);
            cycles = 8;
            break;
        case RES_3_E:
            gb->de.byte.e = gb_res(3, gb->de.byte.e);
            cycles = 8;
            break;
        case RES_3_H:
            gb->hl.byte.h = gb_res(3, gb->hl.byte.h);
            cycles = 8;
            break;
        case RES_3_L:
            gb->hl.byte.l = gb_res(3, gb->hl.byte.l);
            cycles = 8;
            break;
        case RES_3_MHL:
            gb_write_u8(gb, gb->hl.word, gb_res(3, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case RES_3_A:
            gb->a = gb_res(3, gb->a);
            cycles = 8;
            break;
        case RES_4_B:
            gb->bc.byte.b = gb_res(4, gb->bc.byte.b);
            cycles = 8;
            break;
        case RES_4_C:
            gb->bc.byte.c = gb_res(4, gb->bc.byte.c);
            cycles = 8;
            break;
        case RES_4_D:
            gb->de.byte.d = gb_res(4, gb->de.byte.d);
            cycles = 8;
            break;
        case RES_4_E:
            gb->de.byte.e = gb_res(4, gb->de.byte.e);
            cycles = 8;
            break;
        case RES_4_H:
            gb->hl.byte.h = gb_res(4, gb->hl.byte.h);
            cycles = 8;
            break;
        case RES_4_L:
            gb->hl.byte.l = gb_res(4, gb->hl.byte.l);
            cycles = 8;
            break;
        case RES_4_MHL:
            gb_write_u8(gb, gb->hl.word, gb_res(4, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case RES_4_A:
            gb->a = gb_res(4, gb->a);
            cycles = 8;
            break;
        case RES_5_B:
            gb->bc.byte.b = gb_res(5, gb->bc.byte.b);
            cycles = 8;
            break;
        case RES_5_C:
            gb->bc.byte.c = gb_res(5, gb->bc.byte.c);
            cycles = 8;
            break;
        case RES_5_D:
            gb->de.byte.d = gb_res(5, gb->de.byte.d);
            cycles = 8;
            break;
        case RES_5_E:
            gb->de.byte.e = gb_res(5, gb->de.byte.e);
            cycles = 8;
            break;
        case RES_5_H:
            gb->hl.byte.h = gb_res(5, gb->hl.byte.h);
            cycles = 8;
            break;
        case RES_5_L:
            gb->hl.byte.l = gb_res(5, gb->hl.byte.l);
            cycles = 8;
            break;
        case RES_5_MHL:
            gb_write_u8(gb, gb->hl.word, gb_res(5, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case RES_5_A:
            gb->a = gb_res(5, gb->a);
            cycles = 8;
            break;
        case RES_6_B:
            gb->bc.byte.b = gb_res(6, gb->bc.byte.b);
            cycles = 8;
            break;
        case RES_6_C:
            gb->bc.byte.c = gb_res(6, gb->bc.byte.c);
            cycles = 8;
            break;
        case RES_6_D:
            gb->de.byte.d = gb_res(6, gb->de.byte.d);
            cycles = 8;
            break;
        case RES_6_E:
            gb->de.byte.e = gb_res(6, gb->de.byte.e);
            cycles = 8;
            break;
        case RES_6_H:
            gb->hl.byte.h = gb_res(6, gb->hl.byte.h);
            cycles = 8;
            break;
        case RES_6_L:
            gb->hl.byte.l = gb_res(6, gb->hl.byte.l);
            cycles = 8;
            break;
        case RES_6_MHL:
            gb_write_u8(gb, gb->hl.word, gb_res(6, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case RES_6_A:
            gb->a = gb_res(6, gb->a);
            cycles = 8;
            break;
        case RES_7_B:
            gb->bc.byte.b = gb_res(7, gb->bc.byte.b);
            cycles = 8;
            break;
        case RES_7_C:
            gb->bc.byte.c = gb_res(7, gb->bc.byte.c);
            cycles = 8;
            break;
        case RES_7_D:
            gb->de.byte.d = gb_res(7, gb->de.byte.d);
            cycles = 8;
            break;
        case RES_7_E:
            gb->de.byte.e = gb_res(7, gb->de.byte.e);
            cycles = 8;
            break;
        case RES_7_H:
            gb->hl.byte.h = gb_res(7, gb->hl.byte.h);
            cycles = 8;
            break;
        case RES_7_L:
            gb->hl.byte.l = gb_res(7, gb->hl.byte.l);
            cycles = 8;
            break;
        case RES_7_MHL:
            gb_write_u8(gb, gb->hl.word, gb_res(7, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case RES_7_A:
            gb->a = gb_res(7, gb->a);
            cycles = 8;
            break;
        case SET_0_B:
            gb->bc.byte.b = gb_set(0, gb->bc.byte.b);
            cycles = 8;
            break;
        case SET_0_C:
            gb->bc.byte.c = gb_set(0, gb->bc.byte.c);
            cycles = 8;
            break;
        case SET_0_D:
            gb->de.byte.d = gb_set(0, gb->de.byte.d);
            cycles = 8;
            break;
        case SET_0_E:
            gb->de.byte.e = gb_set(0, gb->de.byte.e);
            cycles = 8;
            break;
        case SET_0_H:
            gb->hl.byte.h = gb_set(0, gb->hl.byte.h);
            cycles = 8;
            break;
        case SET_0_L:
            gb->hl.byte.l = gb_set(0, gb->hl.byte.l);
            cycles = 8;
            break;
        case SET_0_MHL:
            gb_write_u8(gb, gb->hl.word, gb_set(0, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case SET_0_A:
            gb->a = gb_set(0, gb->a);
            cycles = 8;
            break;
        case SET_1_B:
            gb->bc.byte.b = gb_set(1, gb->bc.byte.b);
            cycles = 8;
            break;
        case SET_1_C:
            gb->bc.byte.c = gb_set(1, gb->bc.byte.c);
            cycles = 8;
            break;
        case SET_1_D:
            gb->de.byte.d = gb_set(1, gb->de.byte.d);
            cycles = 8;
            break;
        case SET_1_E:
            gb->de.byte.e = gb_set(1, gb->de.byte.e);
            cycles = 8;
            break;
        case SET_1_H:
            gb->hl.byte.h = gb_set(1, gb->hl.byte.h);
            cycles = 8;
            break;
        case SET_1_L:
            gb->hl.byte.l = gb_set(1, gb->hl.byte.l);
            cycles = 8;
            break;
        case SET_1_MHL:
            gb_write_u8(gb, gb->hl.word, gb_set(1, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case SET_1_A:
            gb->a = gb_set(1, gb->a);
            cycles = 8;
            break;
        case SET_2_B:
            gb->bc.byte.b = gb_set(2, gb->bc.byte.b);
            cycles = 8;
            break;
        case SET_2_C:
            gb->bc.byte.c = gb_set(2, gb->bc.byte.c);
            cycles = 8;
            break;
        case SET_2_D:
            gb->de.byte.d = gb_set(2, gb->de.byte.d);
            cycles = 8;
            break;
        case SET_2_E:
            gb->de.byte.e = gb_set(2, gb->de.byte.e);
            cycles = 8;
            break;
        case SET_2_H:
            gb->hl.byte.h = gb_set(2, gb->hl.byte.h);
            cycles = 8;
            break;
        case SET_2_L:
            gb->hl.byte.l = gb_set(2, gb->hl.byte.l);
            cycles = 8;
            break;
        case SET_2_MHL:
            gb_write_u8(gb, gb->hl.word, gb_set(2, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case SET_2_A:
            gb->a = gb_set(2, gb->a);
            cycles = 8;
            break;
        case SET_3_B:
            gb->bc.byte.b = gb_set(3, gb->bc.byte.b);
            cycles = 8;
            break;
        case SET_3_C:
            gb->bc.byte.c = gb_set(3, gb->bc.byte.c);
            cycles = 8;
            break;
        case SET_3_D:
            gb->de.byte.d = gb_set(3, gb->de.byte.d);
            cycles = 8;
            break;
        case SET_3_E:
            gb->de.byte.e = gb_set(3, gb->de.byte.e);
            cycles = 8;
            break;
        case SET_3_H:
            gb->hl.byte.h = gb_set(3, gb->hl.byte.h);
            cycles = 8;
            break;
        case SET_3_L:
            gb->hl.byte.l = gb_set(3, gb->hl.byte.l);
            cycles = 8;
            break;
        case SET_3_MHL:
            gb_write_u8(gb, gb->hl.word, gb_set(3, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case SET_3_A:
            gb->a = gb_set(3, gb->a);
            cycles = 8;
            break;
        case SET_4_B:
            gb->bc.byte.b = gb_set(4, gb->bc.byte.b);
            cycles = 8;
            break;
        case SET_4_C:
            gb->bc.byte.c = gb_set(4, gb->bc.byte.c);
            cycles = 8;
            break;
        case SET_4_D:
            gb->de.byte.d = gb_set(4, gb->de.byte.d);
            cycles = 8;
            break;
        case SET_4_E:
            gb->de.byte.e = gb_set(4, gb->de.byte.e);
            cycles = 8;
            break;
        case SET_4_H:
            gb->hl.byte.h = gb_set(4, gb->hl.byte.h);
            cycles = 8;
            break;
        case SET_4_L:
            gb->hl.byte.l = gb_set(4, gb->hl.byte.l);
            cycles = 8;
            break;
        case SET_4_MHL:
            gb_write_u8(gb, gb->hl.word, gb_set(4, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case SET_4_A:
            gb->a = gb_set(4, gb->a);
            cycles = 8;
            break;
        case SET_5_B:
            gb->bc.byte.b = gb_set(5, gb->bc.byte.b);
            cycles = 8;
            break;
        case SET_5_C:
            gb->bc.byte.c = gb_set(5, gb->bc.byte.c);
            cycles = 8;
            break;
        case SET_5_D:
            gb->de.byte.d = gb_set(5, gb->de.byte.d);
            cycles = 8;
            break;
        case SET_5_E:
            gb->de.byte.e = gb_set(5, gb->de.byte.e);
            cycles = 8;
            break;
        case SET_5_H:
            gb->hl.byte.h = gb_set(5, gb->hl.byte.h);
            cycles = 8;
            break;
        case SET_5_L:
            gb->hl.byte.l = gb_set(5, gb->hl.byte.l);
            cycles = 8;
            break;
        case SET_5_MHL:
            gb_write_u8(gb, gb->hl.word, gb_set(5, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case SET_5_A:
            gb->a = gb_set(5, gb->a);
            cycles = 8;
            break;
        case SET_6_B:
            gb->bc.byte.b = gb_set(6, gb->bc.byte.b);
            cycles = 8;
            break;
        case SET_6_C:
            gb->bc.byte.c = gb_set(6, gb->bc.byte.c);
            cycles = 8;
            break;
        case SET_6_D:
            gb->de.byte.d = gb_set(6, gb->de.byte.d);
            cycles = 8;
            break;
        case SET_6_E:
            gb->de.byte.e = gb_set(6, gb->de.byte.e);
            cycles = 8;
            break;
        case SET_6_H:
            gb->hl.byte.h = gb_set(6, gb->hl.byte.h);
            cycles = 8;
            break;
        case SET_6_L:
            gb->hl.byte.l = gb_set(6, gb->hl.byte.l);
            cycles = 8;
            break;
        case SET_6_MHL:
            gb_write_u8(gb, gb->hl.word, gb_set(6, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case SET_6_A:
            gb->a = gb_set(6, gb->a);
            cycles = 8;
            break;
        case SET_7_B:
            gb->bc.byte.b = gb_set(7, gb->bc.byte.b);
            cycles = 8;
            break;
        case SET_7_C:
            gb->bc.byte.c = gb_set(7, gb->bc.byte.c);
            cycles = 8;
            break;
        case SET_7_D:
            gb->de.byte.d = gb_set(7, gb->de.byte.d);
            cycles = 8;
            break;
        case SET_7_E:
            gb->de.byte.e = gb_set(7, gb->de.byte.e);
            cycles = 8;
            break;
        case SET_7_H:
            gb->hl.byte.h = gb_set(7, gb->hl.byte.h);
            cycles = 8;
            break;
        case SET_7_L:
            gb->hl.byte.l = gb_set(7, gb->hl.byte.l);
            cycles = 8;
            break;
        case SET_7_MHL:
            gb_write_u8(gb, gb->hl.word, gb_set(7, gb_read_u8(gb, gb->hl.word)));
            cycles = 16;
            break;
        case SET_7_A:
            gb->a = gb_set(7, gb->a);
            cycles = 8;
            break;
        }
        break;
    case CALL_Z_U16:
        if (gb->flags.z) {
            gb_call(gb, gb_read_imm16(gb));
            cycles = 24;
        } else {
            gb->pc += 2;
            cycles = 12;
        }
        break;
    case CALL_U16:
        gb_call(gb, gb_read_imm16(gb));
        cycles = 24;
        break;
    case ADC_U8:
        gb_adc(gb, gb_read_imm8(gb));
        cycles = 8;
        break;
    case RST_0X08:
        gb_call(gb, 0x08);
        cycles = 16;
        break;
    case RET_NC:
        if (!gb->flags.c) {
            gb_ret(gb);
            cycles = 20;
        } else {
            cycles = 8;
        }
        break;
    case POP_DE:
        gb->de.word = gb_pop(gb);
        cycles = 12;
        break;
    case JP_NC_U16:
        if (!gb->flags.c) {
            gb->pc = gb_read_imm16(gb);
            cycles = 16;
        } else {
            gb->pc += 2;
            cycles = 12;
        }
        break;
    case UNUSED_D3:
        break;
    case CALL_NC_U16:
        if (!gb->flags.c) {
            gb_call(gb, gb_read_imm16(gb));
            cycles = 24;
        } else {
            gb->pc += 2;
            cycles = 12;
        }
        break;
    case PUSH_DE:
        gb_push(gb, gb->de.word);
        cycles = 16;
        break;
    case SUB_U8:
        gb_sub(gb, gb_read_imm8(gb));
        cycles = 8;
        break;
    case RST_0X10:
        gb_call(gb, 0x10);
        cycles = 16;
        break;
    case RET_C:
        if (gb->flags.c) {
            gb_ret(gb);
            cycles = 20;
        } else {
            cycles = 8;
        }
        break;
    case RETI:
        gb_ret(gb);
        gb->ime = 1;
        cycles = 16;
        break;
    case JP_C_U16:
        if (gb->flags.c) {
            gb->pc = gb_read_imm16(gb);
            cycles = 16;
        } else {
            gb->pc += 2;
            cycles = 12;
        }
        break;
    case UNUSED_DB:
        cycles = 4;
        break;
    case CALL_C_U16:
        if (gb->flags.c) {
            gb_call(gb, gb_read_imm16(gb));
            cycles = 24;
        } else {
            gb->pc += 2;
            cycles = 12;
        }
        break;
    case UNUSED_DD:
        cycles = 4;
        break;
    case SBC_U8:
        gb_sbc(gb, gb_read_imm8(gb));
        cycles = 8;
        break;
    case RST_0X18:
        gb_call(gb, 0x18);
        cycles = 16;
        break;
    case LDH_MU8_A:
        gb_write_u8(gb, gb_read_imm8(gb) | 0xFF00, gb->a);
        cycles = 12;
        break;
    case POP_HL:
        gb->hl.word = gb_pop(gb);
        cycles = 12;
        break;
    case LDH_MC_A:
        gb_write_u8(gb, gb->bc.byte.c | 0xFF00, gb->a);
        cycles = 8;
        break;
    case UNUSED_E3:
        cycles = 4;
        break;
    case UNUSED_E4:
        cycles = 4;
        break;
    case PUSH_HL:
        gb_push(gb, gb->hl.word);
        cycles = 16;
        break;
    case AND_U8:
        gb_and(gb, gb_read_imm8(gb));
        cycles = 8;
        break;
    case RST_0X20:
        gb_call(gb, 0x20);
        cycles = 16;
        break;
    case ADD_SP_S8: {
        u16 byte = (u16)(s16)(s8)gb_read_imm8(gb);
        gb->flags.z = 0;
        gb->flags.n = 0;
        gb->flags.h = (gb->sp & 0x0F) + (byte & 0x0F) > 0x0F;
        gb->flags.c = (gb->sp & 0xFF) + (byte & 0xFF) > 0xFF;
        gb->sp += byte;
        cycles = 16;
        break;
    }
    case JP_HL:
        gb->pc = gb->hl.word;
        cycles = 4;
        break;
    case LD_MU16_A:
        gb_write_u8(gb, gb_read_imm16(gb), gb->a);
        cycles = 16;
        break;
    case UNUSED_EB:
        cycles = 4;
        break;
    case UNUSED_EC:
        cycles = 4;
        break;
    case UNUSED_ED:
        cycles = 4;
        break;
    case XOR_U8:
        gb_xor(gb, gb_read_imm8(gb));
        cycles = 8;
        break;
    case RST_0X28:
        gb_call(gb, 0x28);
        cycles = 16;
        break;
    case LD_A_MU8:
        gb->a = gb_read_u8(gb, gb_read_imm8(gb) | 0xFF00);
        cycles = 12;
        break;
    case POP_AF: {
        u16 value = gb_pop(gb);
        gb->flags.c = !!(value & (1 << 4));
        gb->flags.h = !!(value & (1 << 5));
        gb->flags.n = !!(value & (1 << 6));
        gb->flags.z = !!(value & (1 << 7));
        gb->a = value >> 8;
        cycles = 12;
        break;
    }
    case LDH_A_MC:
        gb->a = gb_read_u8(gb, gb->bc.byte.c | 0xFF00);
        cycles = 8;
        break;
    case DI:
        gb->ime_scheduled = 0;
        gb->ime = 0;
        cycles = 4;
        break;
    case UNUSED_F4:
        cycles = 4;
        break;
    case PUSH_AF:
        gb_push(gb, ((gb->flags.c << 4) | (gb->flags.h << 5) | (gb->flags.n << 6) | (gb->flags.z << 7)) | (gb->a << 8));
        cycles = 16;
        break;
    case OR_U8:
        gb_or(gb, gb_read_imm8(gb));
        cycles = 8;
        break;
    case RST_0X30:
        gb_call(gb, 0x30);
        cycles = 16;
        break;
    case LD_HL_SP_U8: {
        u16 byte = (u16)(s16)(s8)gb_read_imm8(gb);
        gb->flags.z = 0;
        gb->flags.n = 0;
        gb->flags.h = (gb->sp & 0x0F) + (byte & 0x0F) > 0x0F;
        gb->flags.c = (gb->sp & 0xFF) + (byte & 0xFF) > 0xFF;
        gb->hl.word = gb->sp + byte;
        cycles = 12;
        break;
    }
    case LD_SP_HL:
        gb->sp = gb->hl.word;
        cycles = 8;
        break;
    case LD_A_MU16:
        gb->a = gb_read_u8(gb, gb_read_imm16(gb));
        cycles = 16;
        break;
    case EI:
        gb->ime_scheduled = 1;
        cycles = 4;
        break;
    case UNUSED_FC:
        cycles = 4;
        break;
    case UNUSED_FD:
        cycles = 4;
        break;
    case CP_U8:
        gb_cp(gb, gb_read_imm8(gb));
        cycles = 8;
        break;
    case RST_0X38:
        gb_call(gb, 0x38);
        cycles = 16;
        break;
    }
    if (cycles == 0xFF)
        fprintf(stderr, "inst: %.2x", inst);
    assert(cycles != 0xFF);

    if (gb->ime_scheduled && inst != EI) {
        gb->ime = 1;
        gb->ime_scheduled = 0;
    }

    if (gb->cycles_in_divider + cycles > 0xFF)
        ++gb->io_registers[DIVIDER];
    gb->cycles_in_divider += cycles;

    u8 timer_control = gb->io_registers[TIMER_CONTROL];
    u16 timer_cycles;
    if ((timer_control & 3) == 0)
        timer_cycles = 1024;
    else if ((timer_control & 3) == 1)
        timer_cycles = 16;
    else if ((timer_control & 3) == 2)
        timer_cycles = 64;
    else if ((timer_control & 3) == 3)
        timer_cycles = 256;
    if (timer_control & (1 << 2)) {
        gb->cycles_in_timer += cycles;
        if (gb->cycles_in_timer >= timer_cycles) {
            gb->cycles_in_timer -= timer_cycles;
            if (gb->io_registers[TIMER] == 0xFF) {
                gb->io_registers[TIMER] = gb->io_registers[TIMER_MOD];
                gb->io_registers[INT_FLAG] |= INT_TIMER;
            } else {
                ++gb->io_registers[TIMER];
            }
        }
    }

    if (gb->cycles_left_in_dma) {
        if (cycles > gb->cycles_left_in_dma) {
            gb->cycles_left_in_dma = 0;
        } else {
            gb->cycles_left_in_dma -= cycles;
            return 0;
        }
    }

    int vblank = 0;

    // Check whether the LCD is enabled.
    if (gb->io_registers[LCD_CONTROL] & (1 << 7)) {
        u8 old_mode = gb->io_registers[LCD_STATUS] & 3;
        u8 mode = old_mode;
        u8 lcd_y = gb->io_registers[LCD_Y];
        u8 int_source = 0;
        if (lcd_y >= LCD_HEIGHT) {
            mode = MODE_VBLANK;
            int_source = SRC_VBLANK;
        } else if (gb->cycles_in_scanline < 80) {
            mode = MODE_OAM;
            int_source = SRC_OAM;
        } else if (gb->cycles_in_scanline >= 80 && gb->cycles_in_scanline < 252) {
            if (!gb->line_drawn) {
                u8 bg_palette[4];
                u8 bg_palette_data = gb->io_registers[BG_PALETTE];
                bg_palette[0] = bg_palette_data & 3;
                bg_palette[1] = (bg_palette_data >> 2) & 3;
                bg_palette[2] = (bg_palette_data >> 4) & 3;
                bg_palette[3] = (bg_palette_data >> 6) & 3;
                u8 o0_palette[4];
                u8 o0_palette_data = gb->io_registers[O0_PALETTE];
                o0_palette[1] = (o0_palette_data >> 2) & 3;
                o0_palette[2] = (o0_palette_data >> 4) & 3;
                o0_palette[3] = (o0_palette_data >> 6) & 3;
                u8 o1_palette[4];
                u8 o1_palette_data = gb->io_registers[O1_PALETTE];
                o1_palette[1] = (o1_palette_data >> 2) & 3;
                o1_palette[2] = (o1_palette_data >> 4) & 3;
                o1_palette[3] = (o1_palette_data >> 6) & 3;
                if (gb->io_registers[LCD_CONTROL] & 1) {
                    u8 y = lcd_y + gb->io_registers[SCROLL_Y];
                    u8 scroll_x = gb->io_registers[SCROLL_X];
                    u16 bg_tilemap_start = gb->io_registers[LCD_CONTROL] & (1 << 3) ? 0x1C00 : 0x1800;
                    u16 window_tilemap_start = gb->io_registers[LCD_CONTROL] & (1 << 6) ? 0x1C00 : 0x1800;
                    u16 bg_start_index = bg_tilemap_start + 32 * (y / 8);
                    u16 window_start_index = window_tilemap_start + 32 * (gb->window_line / 8);
                    u8 window_x = gb->io_registers[WINDOW_X] - 7;
                    u8 window_y = gb->io_registers[WINDOW_Y];
                    u8 window_visible = (gb->io_registers[LCD_CONTROL] & (1 << 5)) && window_x < LCD_WIDTH && window_y <= lcd_y;
                    u8 tiles_unsigned = gb->io_registers[LCD_CONTROL] & (1 << 4);
                    for (u8 lcd_x = 0; lcd_x < LCD_WIDTH; lcd_x++) {
                        if (window_visible && window_x <= lcd_x) {
                            u16 index = window_start_index + (lcd_x - window_x) / 8;
                            u8 tile = gb->vram[index];
                            u16 tile_index;
                            if (tiles_unsigned)
                                tile_index = tile * 16;
                            else
                                tile_index = 0x1000 + (s8)tile * 16;
                            u16 tile_row_index = tile_index + 2 * (gb->window_line % 8);
                            u8 byte_0 = gb->vram[tile_row_index];
                            u8 byte_1 = gb->vram[tile_row_index + 1];
                            u8 pixel_index = 7 - (lcd_x - window_x) % 8;
                            u8 color = (!!(byte_0 & (1 << pixel_index))) | (!!(byte_1 & (1 << pixel_index)) << 1);
                            gb->screen[lcd_y][lcd_x] = bg_palette[color];
                        } else {
                            u8 x = lcd_x + scroll_x;
                            u16 index = bg_start_index + x / 8;
                            u8 tile = gb->vram[index];
                            u16 tile_index;
                            if (tiles_unsigned)
                                tile_index = tile * 16;
                            else
                                tile_index = 0x1000 + (s8)tile * 16;
                            u16 tile_row_index = tile_index + 2 * (y % 8);
                            u8 byte_0 = gb->vram[tile_row_index];
                            u8 byte_1 = gb->vram[tile_row_index + 1];
                            u8 pixel_index = 7 - x % 8;
                            u8 color = (!!(byte_0 & (1 << pixel_index))) | (!!(byte_1 & (1 << pixel_index)) << 1);
                            gb->screen[lcd_y][lcd_x] = bg_palette[color];
                        }
                    }
                    if (window_visible)
                        gb->window_line++;
                }
                if (gb->io_registers[LCD_CONTROL] & (1 << 1)) {
                    // TODO: order sprites based on x coordinate.
                    u8 sprites[10];
                    u8 sprite_count = 0;
                    u8 two_tiles = gb->io_registers[LCD_CONTROL] & (1 << 2);
                    for (u8 i = 0; i < 0xA0 && sprite_count < 10; i += 4) {
                        u8 y = gb->oam[i] - 16;
                        if (y <= lcd_y && ((!two_tiles && y + 7 >= lcd_y) || (two_tiles && y + 15 >= lcd_y)))
                            sprites[sprite_count++] = i;
                    }
                    for (int i = sprite_count - 1; i >= 0; i--) {
                        u8 start = sprites[i];
                        u8 y = gb->oam[start] - 16;
                        u8 x = gb->oam[start + 1] - 8;
                        u8 tile = gb->oam[start + 2];
                        if (two_tiles)
                            tile &= ~1;
                        u8 flags = gb->oam[start + 3];
                        u8 y_index = flags & (1 << 6) ? (two_tiles ? 15 : 7) - (lcd_y - y) : lcd_y - y;
                        u16 tile_row_index = (tile * 16) + 2 * y_index;
                        u8 byte_0 = gb->vram[tile_row_index];
                        u8 byte_1 = gb->vram[tile_row_index + 1];
                        for (u8 j = x; j < MIN(x + 8, LCD_WIDTH); j++) {
                            u8 pixel_index = flags & (1 << 5) ? j - x : 7 - (j - x);
                            u8 color = (!!(byte_0 & (1 << pixel_index))) | (!!(byte_1 & (1 << pixel_index)) << 1);
                            if (color && !((flags & (1 << 7)) && gb->screen[lcd_y][j]))
                                gb->screen[lcd_y][j] = (flags & (1 << 4) ? o1_palette : o0_palette)[color];
                        }
                    }
                }
                gb->line_drawn = 1;
            }
            mode = MODE_VRAM;
        } else {
            mode = MODE_HBLANK;
            int_source = SRC_HBLANK;
        }
        u8 lcd_y_cmp = gb->io_registers[LCD_Y_CMP];
        gb->io_registers[LCD_STATUS] = mode | (lcd_y == lcd_y_cmp) << 2 | (gb->io_registers[LCD_STATUS] & 0xF0);
        if (mode != old_mode && (gb->io_registers[LCD_STATUS] & int_source))
            gb->io_registers[INT_FLAG] |= INT_STATUS;

        gb->cycles_in_scanline += cycles;
        if (gb->cycles_in_scanline >= 456) {
            gb->cycles_in_scanline -= 456;
            gb->io_registers[LCD_Y]++;
            gb->line_drawn = 0;
            if (gb->io_registers[LCD_Y] == LCD_HEIGHT) {
                gb->io_registers[INT_FLAG] |= INT_VBLANK;
                gb->window_line = 0;
                vblank = 1;
            }
            if (gb->io_registers[LCD_Y] == lcd_y_cmp && (gb->io_registers[LCD_STATUS] & SRC_LYC))
                gb->io_registers[INT_FLAG] |= INT_STATUS;
        }
    }

    if (gb->ie & gb->io_registers[INT_FLAG])
        gb->halted = 0;
    if (gb->ime) {
        if ((gb->ie & INT_VBLANK) && (gb->io_registers[INT_FLAG] & INT_VBLANK)) {
            gb->io_registers[INT_FLAG] &= ~INT_VBLANK;
            gb->ime = 0;
            gb_call(gb, 0x40);
            gb->cycles_in_scanline += 5;
        } else if ((gb->ie & INT_STATUS) && (gb->io_registers[INT_FLAG] & INT_STATUS)) {
            gb->io_registers[INT_FLAG] &= ~INT_STATUS;
            gb->ime = 0;
            gb_call(gb, 0x48);
            gb->cycles_in_scanline += 5;
        } else if ((gb->ie & INT_TIMER) && (gb->io_registers[INT_FLAG] & INT_TIMER)) {
            gb->io_registers[INT_FLAG] &= ~INT_TIMER;
            gb->ime = 0;
            gb_call(gb, 0x50);
            gb->cycles_in_scanline += 5;
        } else if ((gb->ie & INT_SERIAL) && (gb->io_registers[INT_FLAG] & INT_SERIAL)) {
            gb->io_registers[INT_FLAG] &= ~INT_SERIAL;
            gb->ime = 0;
            gb_call(gb, 0x58);
            gb->cycles_in_scanline += 5;
        } else if ((gb->ie & INT_JOYPAD) && (gb->io_registers[INT_FLAG] & INT_JOYPAD)) {
            gb->io_registers[INT_FLAG] &= ~INT_JOYPAD;
            gb->ime = 0;
            gb_call(gb, 0x60);
            gb->cycles_in_scanline += 5;
        }
    }

    return vblank;
}

int main(int argc, char **argv) {
    GameBoy gb = {0};

    int file = open("dmg_boot.bin", O_RDONLY);
    read(file, gb.boot_rom, sizeof(gb.boot_rom));
    close(file);

    if (argc < 2) {
        fprintf(stderr, "usage: %s <ROM file>\n", argv[0]);
        exit(1);
    }

    file = open(argv[1], O_RDONLY);
    read(file, gb.rom, sizeof(gb.rom));

    Display *d = XOpenDisplay(NULL);
    if (d == NULL) {
        fprintf(stderr, "Cannot open display\n");
        exit(1);
    }

    int s = DefaultScreen(d);
    int width = 2 * LCD_WIDTH;
    int height = 2 * LCD_HEIGHT;
    Window w = XCreateSimpleWindow(d, RootWindow(d, s), 10, 10, width, height, 1,
                                   BlackPixel(d, s), WhitePixel(d, s));
    XSelectInput(d, w, ExposureMask | KeyPressMask | KeyReleaseMask);
    XMapWindow(d, w);
    int defaultScreen = DefaultScreen(d);
    int screenBitDepth = 24;
    XVisualInfo visinfo = {0};
    if (!XMatchVisualInfo(d, defaultScreen, screenBitDepth, TrueColor, &visinfo)) {
        printf("No matching visual info\n");
        exit(1);
    }

    GC gc = DefaultGC(d, s);
    int pixelBits = 32;
    int pixelBytes = pixelBits/8;
    int windowBufferSize = width*height*pixelBytes;
    char *mem  = malloc(windowBufferSize);
    XImage *xWindowBuffer = XCreateImage(d, visinfo.visual, visinfo.depth,
                                         ZPixmap, 0, mem, width, height,
                                         pixelBits, 0);

    while (1) {
        struct timespec start_time;
        clock_gettime(CLOCK_MONOTONIC, &start_time);

        XEvent e;
        while (XCheckWindowEvent(d, w, KeyPressMask | KeyReleaseMask, &e)) {
            if (e.type == KeyPress) {
                if (e.xkey.keycode == XKeysymToKeycode(d, XK_q))
                    goto finish;
                if (e.xkey.keycode == XKeysymToKeycode(d, XK_w)) {
                    if (gb.io_registers[JOYPAD] & (1 << 4))
                        gb.io_registers[INT_FLAG] |= INT_JOYPAD;
                    gb.input |= (1 << 2);
                } else if (e.xkey.keycode == XKeysymToKeycode(d, XK_a)) {
                    if (gb.io_registers[JOYPAD] & (1 << 4))
                        gb.io_registers[INT_FLAG] |= INT_JOYPAD;
                    gb.input |= (1 << 1);
                } else if (e.xkey.keycode == XKeysymToKeycode(d, XK_s)) {
                    if (gb.io_registers[JOYPAD] & (1 << 4))
                        gb.io_registers[INT_FLAG] |= INT_JOYPAD;
                    gb.input |= (1 << 3);
                } else if (e.xkey.keycode == XKeysymToKeycode(d, XK_d)) {
                    if (gb.io_registers[JOYPAD] & (1 << 4))
                        gb.io_registers[INT_FLAG] |= INT_JOYPAD;
                    gb.input |= (1 << 0);
                } else if (e.xkey.keycode == XKeysymToKeycode(d, XK_k)) {
                    if (gb.io_registers[JOYPAD] & (1 << 5))
                        gb.io_registers[INT_FLAG] |= INT_JOYPAD;
                    gb.input |= (1 << 4);
                } else if (e.xkey.keycode == XKeysymToKeycode(d, XK_j)) {
                    if (gb.io_registers[JOYPAD] & (1 << 5))
                        gb.io_registers[INT_FLAG] |= INT_JOYPAD;
                    gb.input |= (1 << 5);
                } else if (e.xkey.keycode == XKeysymToKeycode(d, XK_Return)) {
                    if (gb.io_registers[JOYPAD] & (1 << 5))
                        gb.io_registers[INT_FLAG] |= INT_JOYPAD;
                    gb.input |= (1 << 7);
                } else if (e.xkey.keycode == XKeysymToKeycode(d, XK_backslash)) {
                    if (gb.io_registers[JOYPAD] & (1 << 5))
                        gb.io_registers[INT_FLAG] |= INT_JOYPAD;
                    gb.input |= (1 << 6);
                }
            } else if (e.type == KeyRelease) {
                if (e.xkey.keycode == XKeysymToKeycode(d, XK_w))
                    gb.input &= ~(1 << 2);
                else if (e.xkey.keycode == XKeysymToKeycode(d, XK_a))
                    gb.input &= ~(1 << 1);
                else if (e.xkey.keycode == XKeysymToKeycode(d, XK_s))
                    gb.input &= ~(1 << 3);
                else if (e.xkey.keycode == XKeysymToKeycode(d, XK_d))
                    gb.input &= ~(1 << 0);
                else if (e.xkey.keycode == XKeysymToKeycode(d, XK_k))
                    gb.input &= ~(1 << 4);
                else if (e.xkey.keycode == XKeysymToKeycode(d, XK_j))
                    gb.input &= ~(1 << 5);
                else if (e.xkey.keycode == XKeysymToKeycode(d, XK_Return))
                    gb.input &= ~(1 << 7);
                else if (e.xkey.keycode == XKeysymToKeycode(d, XK_backslash))
                    gb.input &= ~(1 << 6);
            }
        }

        while (!gb_step(&gb))
            ;

        for (int y = 0; y < LCD_HEIGHT; y++) {
            for (int x = 0; x < LCD_WIDTH; x++) {
                u8 color = gb.screen[y][x];
                if (color == 0) {
                    ((unsigned int *)mem)[(y * 2) * width + (x * 2)] = 0xffffff;
                    ((unsigned int *)mem)[(y * 2) * width + (x * 2 + 1)] = 0xffffff;
                    ((unsigned int *)mem)[(y * 2 + 1) * width + (x * 2)] = 0xffffff;
                    ((unsigned int *)mem)[(y * 2 + 1) * width + (x * 2 + 1)] = 0xffffff;
                } else if (color == 1) {
                    ((unsigned int *)mem)[(y * 2) * width + (x * 2)] = 0xaaaaaa;
                    ((unsigned int *)mem)[(y * 2) * width + (x * 2 + 1)] = 0xaaaaaa;
                    ((unsigned int *)mem)[(y * 2 + 1) * width + (x * 2)] = 0xaaaaaa;
                    ((unsigned int *)mem)[(y * 2 + 1) * width + (x * 2 + 1)] = 0xaaaaaa;
                } else if (color == 2) {
                    ((unsigned int *)mem)[(y * 2) * width + (x * 2)] = 0x555555;
                    ((unsigned int *)mem)[(y * 2) * width + (x * 2 + 1)] = 0x555555;
                    ((unsigned int *)mem)[(y * 2 + 1) * width + (x * 2)] = 0x555555;
                    ((unsigned int *)mem)[(y * 2 + 1) * width + (x * 2 + 1)] = 0x555555;
                } else if (color == 3) {
                    ((unsigned int *)mem)[(y * 2) * width + (x * 2)] = 0;
                    ((unsigned int *)mem)[(y * 2) * width + (x * 2 + 1)] = 0;
                    ((unsigned int *)mem)[(y * 2 + 1) * width + (x * 2)] = 0;
                    ((unsigned int *)mem)[(y * 2 + 1) * width + (x * 2 + 1)] = 0;
                }
            }
        }

        XPutImage(d, w, gc, xWindowBuffer, 0, 0, 0, 0, width, height);

        struct timespec end_time;
        clock_gettime(CLOCK_MONOTONIC, &end_time);

        if (end_time.tv_sec == start_time.tv_sec || end_time.tv_sec == start_time.tv_sec + 1) {
            u32 diff = end_time.tv_sec == start_time.tv_sec ? end_time.tv_nsec - start_time.tv_nsec : end_time.tv_nsec + (1000000000 - start_time.tv_nsec);
            struct timespec time = {.tv_nsec = (1000000000 / 60) - diff};
            nanosleep(&time, NULL);
        }
    }

finish:
    XCloseDisplay(d);

    return 0;
}
