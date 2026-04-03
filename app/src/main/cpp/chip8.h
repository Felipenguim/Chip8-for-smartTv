//
// Created by felip on 16/07/2025.
//

#ifndef HELLOWORLD_CHIP8_H
#define HELLOWORLD_CHIP8_H
#include<random>
#include<chrono>

class chip8{
public:
    chip8(); //construtor
    void initialize();
    void emulateCycle();
    void loadROM(char const* filename);
    void loadROMFromBytes(const uint8_t* data, size_t length);

    unsigned char keypad[16]{};
    unsigned int video [64*32]{}; //tamnho da tela 2048 pixels
    unsigned char delay_timer{};
    unsigned char sound_timer{};


private:
    unsigned short opcode;
    unsigned char memory[4096] {}; //4kb de memoria total no hardware
    unsigned char V[16] {}; //registradores char (1byte = 8bits)

    unsigned short I{}; //tem na verdade 12 bits e n 16 (registrador de endereço de memória)
    unsigned short pc{}; //program counter (ponteiro principai)

    unsigned short stack [16]{};
    unsigned short sp{}; //pointer da stack

    static constexpr unsigned int START_ADDRESS = 0x200;


    static constexpr unsigned int FONTSET_START_ADDRESS = 0x50;

    std::default_random_engine randGen;
    std::uniform_int_distribution<unsigned char> randByte;


    void OP_NULL();

    //opcodes
    void OP_00E0(); //clean screen
    void OP_00EE(); //RET
    void OP_1NNN(); //Jump para o address NNN
    void OP_2NNN(); //call no address NNN
    void OP_3XNN(); //Skip se Registrador X(Vx) == NN
    void OP_4XNN(); //Skip se Registrador X(Vx) != NN
    void OP_5XY0(); //Skip se Registrador X(Vx) == registrador Y (Vy)
    void OP_6XNN(); // Registrador X(Vx) = NN
    void OP_7XNN(); // Registrador X(Vx) += NN
    void OP_8XY0(); // faz Vx = vy
    void OP_8XY1(); // Vx = Vx OR Vy
    void OP_8XY2(); // Vx = Vx AND Vy
    void OP_8XY3(); // Vx = Vx XOR Vy
    void OP_8XY4(); // Vx = Vx + Vy (set VF = carry)
    void OP_8XY5(); // Vx = Vx - Vy (set VF = NOT borrow)
    void OP_8XY6(); // Vx = Vx >> 1 (set VF = least significant bit before shift)
    void OP_8XY7(); // Vx = Vy - Vx (set VF = NOT borrow)
    void OP_8XYE(); // Vx = Vx << 1 (set VF = most significant bit before shift)

    void OP_9XY0(); // Skip next instruction if Vx != Vy
    void OP_ANNN(); // I = NNN
    void OP_BNNN(); // Jump to location NNN + V0
    void OP_CXNN(); // Vx = random byte AND NN
    void OP_DXYN(); // Display/draw

    void OP_EX9E(); // Skip if key with value Vx is pressed
    void OP_EXA1(); // Skip if key with value Vx is NOT pressed

    void OP_FX07(); // Vx = delay timer
    void OP_FX0A(); // Wait for key press, store in Vx
    void OP_FX15(); // delay_timer = Vx
    void OP_FX18(); // sound_timer = Vx
    void OP_FX1E(); // I += Vx
    void OP_FX29(); // I = location of sprite for digit in Vx
    void OP_FX33(); // Store BCD of Vx in memory[I], [I+1], [I+2]
    void OP_FX55(); // Store registers V0 through Vx in memory starting at I
    void OP_FX65(); // Read into V0 through Vx from memory starting at I

    // funções de dispatch para olhar para as tabelas e pegar as os ponteiros de funções de lá
    void Table0();
    void Table8();
    void TableE();
    void TableF();

    typedef void (chip8::*pointerTable)(); //pointerTable = void(chip8::*)() -> é um tipo que aponta para uma função da classe que retorna vazia e não usa parametros

    pointerTable masterTable[0xF +1];
    pointerTable table8[0xE + 1];
    pointerTable table0[0xE + 1];
    pointerTable tableE[0xE + 1];
    pointerTable tableF[0x65 + 1];

};



extern const unsigned char chip8_fontset[80];

#endif //HELLOWORLD_CHIP8_H
