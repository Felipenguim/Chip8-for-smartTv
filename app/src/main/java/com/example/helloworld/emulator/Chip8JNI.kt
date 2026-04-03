package com.example.helloworld.emulator

class Chip8JNI {
    external fun nativeCreate()
    external fun nativeDestroy()
    external fun nativeLoadROM(romData: ByteArray, length: Int): Boolean
    external fun nativeStep(cycles: Int): Boolean
    external fun nativeGetPixels(outPixels: IntArray)
    external fun nativeKeyDown(chip8Key: Int)
    external fun nativeKeyUp(chip8Key: Int)
    external fun nativeTickTimers()
    external fun nativeIsSoundActive(): Boolean
    external fun nativeReset()

    companion object {
        init {
            System.loadLibrary("helloworld")
        }
    }
}
