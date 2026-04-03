//
// Created by felip on 16/07/2025.
//

#include <iostream>
#include "chip8.h"
#include <fstream>
#include <cstring>

using namespace std;

//FAZER COM ARRAY DE FUNCTION POINTERS E NÃO COM SWITCH GIGANTE

constexpr unsigned int FIRST_NIBBLE = 0xF000;
constexpr unsigned int SECOND_NIBBLE = 0x0F00;
constexpr unsigned int THIRD_NIBBLE = 0x00F0;
constexpr unsigned int FOURTH_NIBBLE = 0x000F;

constexpr unsigned int middleBits12 = 0x0FFF;
constexpr unsigned int finalBits8= 0x00FF;

constexpr  unsigned char chip8_fontset[80] =
        {
                0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
                0x20, 0x60, 0x20, 0x20, 0x70, // 1
                0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
                0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
                0x90, 0x90, 0xF0, 0x10, 0x10, // 4
                0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
                0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
                0xF0, 0x10, 0x20, 0x40, 0x40, // 7
                0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
                0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
                0xF0, 0x90, 0xF0, 0x90, 0x90, // A
                0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
                0xF0, 0x80, 0x80, 0x80, 0xF0, // C
                0xE0, 0x90, 0x90, 0x90, 0xE0, // D
                0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
                0xF0, 0x80, 0xF0, 0x80, 0x80  // F
        };

chip8::chip8() : randGen (std::chrono::system_clock::now().time_since_epoch().count()){   //construtor
    pc = START_ADDRESS;

    for (std::size_t i = 0; i < sizeof(chip8_fontset); ++i){
        memory[FONTSET_START_ADDRESS + i] = chip8_fontset[i];
    }

    randByte = std::uniform_int_distribution<unsigned char>(0, 255);

    masterTable[0x0] = &chip8::Table0;
    masterTable[0x1] = &chip8::OP_1NNN;
    masterTable[0x2] = &chip8::OP_2NNN;
    masterTable[0x3] = &chip8::OP_3XNN;
    masterTable[0x4] = &chip8::OP_4XNN;
    masterTable[0x5] = &chip8::OP_5XY0;
    masterTable[0x6] = &chip8::OP_6XNN;
    masterTable[0x7] = &chip8::OP_7XNN;
    masterTable[0x8] = &chip8::Table8;
    masterTable[0x9] = &chip8::OP_9XY0;
    masterTable[0xA] = &chip8::OP_ANNN;
    masterTable[0xB] = &chip8::OP_BNNN;
    masterTable[0xC] = &chip8::OP_CXNN;
    masterTable[0xD] = &chip8::OP_DXYN;
    masterTable[0xE] = &chip8::TableE;
    masterTable[0xF] = &chip8::TableF;

    for(unsigned int i = 0; i <= 0xE; i++){
        table0[i] = &chip8::OP_NULL;
        table8[i] = &chip8::OP_NULL;
        tableE[i] = &chip8::OP_NULL;

    }
    table0[0x0] = &chip8::OP_00E0;
    table0[0xE] = &chip8::OP_00EE;

    tableE[0xE] = &chip8::OP_EX9E;
    tableE[0x1] = &chip8::OP_EXA1;

    table8[0x0] = &chip8::OP_8XY0;
    table8[0x1] = &chip8::OP_8XY1;
    table8[0x2] = &chip8::OP_8XY2;
    table8[0x3] = &chip8::OP_8XY3;
    table8[0x4] = &chip8::OP_8XY4;
    table8[0x5] = &chip8::OP_8XY5;
    table8[0x6] = &chip8::OP_8XY6;
    table8[0x7] = &chip8::OP_8XY7;
    table8[0xE] = &chip8::OP_8XYE;


    for(unsigned int i = 0; i <= 0x65; i++){
        tableF[i] = &chip8::OP_NULL;
    }

    tableF[0x07] = &chip8::OP_FX07;
    tableF[0x0A] = &chip8::OP_FX0A;
    tableF[0x15] = &chip8::OP_FX15;
    tableF[0x18] = &chip8::OP_FX18;
    tableF[0x1E] = &chip8::OP_FX1E;
    tableF[0x29] = &chip8::OP_FX29;
    tableF[0x33] = &chip8::OP_FX33;
    tableF[0x55] = &chip8::OP_FX55;
    tableF[0x65] = &chip8::OP_FX65;
}


// void chip8::initialize()
// {
//     /* 1. Registradores básicos */
//     pc         = START_ADDRESS;   // execução começa em 0x200
//     opcode     = 0;
//     I          = 0;
//     sp         = 0;
//     delay_timer = 0;
//     sound_timer = 0;

//     /* 2. Limpa todo o estado anterior */
//     std::memset(memory,  0, sizeof(memory));   // 4 KB de RAM
//     std::memset(V,       0, sizeof(V));        // registradores V0-VF
//     std::memset(stack,   0, sizeof(stack));    // pilha
//     std::memset(video,   0, sizeof(video));    // 64×32 pixels
//     std::memset(keypad,  0, sizeof(keypad));   // teclado HEX

//     /* 3. Copia o font-set (80 bytes) para 0x50 */
//     for (std::size_t i = 0; i < sizeof(chip8_fontset); ++i)
//     {
//         memory[FONTSET_START_ADDRESS + i] = chip8_fontset[i];
//     }
// }

void chip8::emulateCycle(){
    // fetch opcode
    opcode = (memory[pc]<<8u) | memory[pc+1];
    pc +=2;
    //opcode será algo como 0xAF45 devo pegar o primeiro digito para saber a operação
    unsigned char digito_instrucao = (opcode & FIRST_NIBBLE) >> 12u;

    ((*this).*(masterTable[digito_instrucao]))();

    if (delay_timer>0){
        delay_timer--;
    }
    if (sound_timer > 0){
        sound_timer--;
    }
}

void chip8::loadROM(char const* filename){
    ifstream file(filename, std::ios::binary | std::ios::ate); //criando um objeto file de tipo ifstream
    //std::ios::ate para ir ao final do arquivo e saber o tamanho

    if (file.is_open()){
        streampos size = file.tellg();
        char * buffer = new char[size];  //isso é o mesmo que std::vector<char> buffer(size)

        //voltando ao inicio do arquivolo para preencher o buffer
        file.seekg(0, std::ios::beg);
        file.read(buffer, size);
        file.close();

        //loadadno a rom na memória
        for(std::size_t i = 0; i< size; i++){
            memory[START_ADDRESS + i] = buffer[i];
        }


        delete[] buffer;
    }
}

void chip8::loadROMFromBytes(const uint8_t* data, size_t length) {
    for (size_t i = 0; i < length; ++i) {
        memory[START_ADDRESS + i] = data[i];
    }
}

void chip8::Table0(){
    ((*this).*(table0[opcode & FOURTH_NIBBLE]))();
}

void chip8::Table8(){
    ((*this).*(table8[opcode & FOURTH_NIBBLE]))();
}

void chip8::TableE(){
    ((*this).*(tableE[opcode & FOURTH_NIBBLE]))();
}

void chip8::TableF(){
    ((*this).*(tableF[opcode & 0x00FFu]))();
}

void chip8::OP_NULL(){}

void chip8::OP_00E0(){
    memset(video, 0, sizeof(video));
} // Clear screen

void chip8::OP_00EE() {

    sp--;
    pc = stack[sp];


} // Return from subroutine

void chip8::OP_1NNN() {
    unsigned short nnn = opcode & middleBits12;
    pc = nnn;
} // Jump to address NNN

void chip8::OP_2NNN() {
    unsigned short nnn = opcode & middleBits12;
    stack[sp] = pc;
    sp++;
    pc = nnn;
} // Call subroutine at NNN

void chip8::OP_3XNN() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8u;
    unsigned char nn = opcode & finalBits8;

    bool skip = (nn == V[x]);

    if (skip){
        pc+=2;
    }
} // Skip next instruction if Vx == NN

void chip8::OP_4XNN() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char nn = opcode & finalBits8;

    bool skip = (nn != V[x]);
    if (skip){
        pc+=2;
    }
} // Skip next instruction if Vx != NN

void chip8::OP_5XY0() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char y = (opcode & THIRD_NIBBLE) >> 4;

    bool skip = (V[y] == V[x]);
    if (skip){
        pc+=2;
    }
} // Skip next instruction if Vx == Vy

void chip8::OP_6XNN() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char nn = opcode & finalBits8;
    V[x] = nn;
} // Set Vx = NN

void chip8::OP_7XNN() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char nn = opcode & finalBits8;

    V[x] += nn;
} // Set Vx = Vx + NN

void chip8::OP_8XY0() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char y = (opcode & THIRD_NIBBLE) >> 4;
    V[x] = V[y];
} // Set Vx = Vy


void chip8::OP_8XY1() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char y = (opcode & THIRD_NIBBLE) >> 4;
    V[x] = (V[x] | V[y]);
} // Set Vx = Vx OR Vy
void chip8::OP_8XY2() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char y = (opcode & THIRD_NIBBLE) >> 4;
    V[x] = (V[x] & V[y]);
} // Set Vx = Vx AND Vy
void chip8::OP_8XY3() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char y = (opcode & THIRD_NIBBLE) >> 4;
    V[x] = (V[x] ^ V[y]);
} // Set Vx = Vx XOR Vy
void chip8::OP_8XY4() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char y = (opcode & THIRD_NIBBLE) >> 4;

    unsigned short soma = V[x] + V[y];

    //a flag é adicionada se a soma é maior que o valor maximo de 8 bits, ou seja maior que 255
    //Flag se houve overflow
    if(soma > 255U){
        V[0xF] = 1;  //V[15]
    }
    else{
        V[0xF] = 0;
    }
    V[x] = soma & 0xFFu;  //255U

} // Add Vy to Vx, set VF = carry  VF = o último registrador
void chip8::OP_8XY5() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char y = (opcode & THIRD_NIBBLE) >> 4;

    short sub = V[x] - V[y];
    if (sub < 0){
        V[0xF] = 0;   //borrow (precisa de emprestimo por ser menor que zero)
        V[x] = sub & 0xFFu;
    }
    else{
        V[0xF] = 1;
        V[x] = sub;
    }
} // Subtract Vy from Vx, set VF = NOT borrow
void chip8::OP_8XY6() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    V[0xF] = V[x] & 0x01; //pega o bit menos sigificativo 0 lsb
    V[x] = V[x] >> 1;


} // Shift Vx right by one, store LSB in VF
void chip8::OP_8XY7() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char y = (opcode & THIRD_NIBBLE) >> 4;

    short sub = V[y] - V[x]; //não usa unsigned pra não dar merda no calculo negativo
    if (sub < 0){
        V[0xF] = 0;   //borrow (precisa de emprestimo por ser menor que zero)
        V[x] = sub & 0xFFu;
    }
    else{
        V[0xF] = 1;
        V[x] = sub;
    }
} // Set Vx = Vy - Vx, set VF = NOT borrow
void chip8::OP_8XYE() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    V[0xF] = (V[x] & 0x80) >> 7; // decimal 128 e em binario 10000000 pega o mais significativo (Faz o deslocamento pra sobrar 1 ou 0 em vf) msb
    V[x] = V[x] << 1;
} // Shift Vx left by one, store MSB in VF

void chip8::OP_9XY0() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char y = (opcode & THIRD_NIBBLE) >> 4;
    if(V[x] != V[y]){
        pc += 2;
    }
} // Skip next instruction if Vx != Vy
void chip8::OP_ANNN() {
    unsigned short nnn = opcode & middleBits12; //endereço
    I = nnn;
} // Set I = NNN
void chip8::OP_BNNN() {
    unsigned short nnn = opcode & middleBits12;
    pc = nnn + V[0];
} // Jump to address NNN + V0
void chip8::OP_CXNN() {
    unsigned char nn = opcode & finalBits8;
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    V[x] = randByte(randGen) & nn;
} // Set Vx = random byte AND NN
void chip8::OP_DXYN() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char y = (opcode & THIRD_NIBBLE) >> 4;
    unsigned char n = (opcode & FOURTH_NIBBLE);

    unsigned char pixelX = V[x] %64;
    unsigned char pixelY = V[y] % 32;

    V[0xF] = 0;

    for (unsigned int row = 0; row < n; row++){
        unsigned char spriteByte = memory[I+row];
        for (unsigned int col =0; col < 8 ; col++){
            unsigned char spritePixel = spriteByte& (0x80u >> col); //ta pegando do que vem
            unsigned int* screenPixel = &video[(pixelY + row) *64 + (pixelX  + col)]; //pegando o pixel certinho na array video que é flat 1d

            // Pixel do sprite passado acesso
            if (spritePixel){
                // Screen pixel  on -> colisão
                if (*screenPixel == 0xFFFFFFFF)
                {
                    V[0xF] = 1;
                }

                // faz o XOR no pixel da screen, apaga o que estiver acesso, acende o apagado
                *screenPixel ^= 0xFFFFFFFF;
            }
        }
    }
} // Draw sprite at (Vx, Vy), height N, set VF on collision

void chip8::OP_EX9E() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char botao = V[x];
    if(keypad[botao]){
        pc += 2;
    }
} // Skip if key in Vx is pressed
void chip8::OP_EXA1() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char botao = V[x];
    if(!keypad[botao]){
        pc += 2;
    }
} // Skip if key in Vx is NOT pressed

void chip8::OP_FX07() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    V[x] = delay_timer;
} // Set Vx = delay_timer
void chip8::OP_FX0A() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    if (keypad[0]){
        V[x] = 0;
        return;
    }
    else if (keypad[1]){
        V[x] = 1;
        return;
    }
    else if (keypad[2]){
        V[x] = 2;
        return;
    }
    else if (keypad[3]){
        V[x] = 3;
        return;
    }
    else if (keypad[4]){
        V[x] = 4;
        return;
    }
    else if (keypad[5]){
        V[x] = 5;
        return;
    }
    else if (keypad[6]){
        V[x] = 6;
        return;
    }
    else if (keypad[7]){
        V[x] = 7;
        return;
    }
    else if (keypad[8]){
        V[x] = 8;
        return;
    }
    else if (keypad[9]){
        V[x] = 9;
        return;
    }
    else if (keypad[10]){
        V[x] = 10;
        return;
    }
    else if (keypad[11]){
        V[x] = 11;
        return;
    }
    else if (keypad[12]){
        V[x] = 12;
        return;
    }
    else if (keypad[13]){
        V[x] = 13;
        return;
    }
    else if (keypad[14]){
        V[x] = 14;
        return;
    }
    else if (keypad[15]){
        V[x] = 15;
        return;
    }
    else{
        pc -= 2; //decrementa em 2 pra voltar para a mesma posição e continuar no wait
    }
} // Wait for key press, store in Vx
void chip8::OP_FX15() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    delay_timer = V[x];
} // Set delay_timer = Vx
void chip8::OP_FX18() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    sound_timer = V[x];
} // Set sound_timer = Vx
void chip8::OP_FX1E() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    I += V[x];
} // Set I = I + Vx
void chip8::OP_FX29() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char digito = V[x];
    I = FONTSET_START_ADDRESS + (digito*5);

} // Set I to sprite location for digit Vx
void chip8::OP_FX33() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    unsigned char value = V[x];

    memory[I + 2] = value %10; //unidades
    value /= 10;

    memory[I + 1] = value %10; //dezenas
    value /= 10;

    memory[I] = value %10; //centenas
    //BCD é um numero decimal
} // Store BCD of Vx in memory at I, I+1, I+2
void chip8::OP_FX55() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    for (int registrador =0; registrador <=x; registrador++){
        memory[I + registrador] = V[registrador];
    }
} // Store from V0 to Vx in memory starting at I
void chip8::OP_FX65() {
    unsigned char x = (opcode & SECOND_NIBBLE) >> 8;
    for (int registrador =0; registrador <=x; registrador++){
        V[registrador] = memory[I + registrador];
    }
} // Read from V0 to Vx from memory starting at I






