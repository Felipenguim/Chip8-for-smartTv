#include <jni.h>
#include <memory>
#include <cstring>
#include <android/log.h>
#include "chip8.h"

#define LOG_TAG "Chip8JNI"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

static std::unique_ptr<chip8> gChip8;

extern "C" {

JNIEXPORT void JNICALL
Java_com_example_helloworld_emulator_Chip8JNI_nativeCreate(JNIEnv*, jobject) {
    gChip8 = std::make_unique<chip8>();
    LOGI("Chip8 criado");
}

JNIEXPORT void JNICALL
Java_com_example_helloworld_emulator_Chip8JNI_nativeDestroy(JNIEnv*, jobject) {
    gChip8.reset();
    LOGI("Chip8 destruido");
}

JNIEXPORT jboolean JNICALL
Java_com_example_helloworld_emulator_Chip8JNI_nativeLoadROM(JNIEnv* env, jobject, jbyteArray data, jint length) {
    if (!gChip8) return JNI_FALSE;
    jbyte* bytes = env->GetByteArrayElements(data, nullptr);
    gChip8->loadROMFromBytes(reinterpret_cast<const uint8_t*>(bytes), static_cast<size_t>(length));
    env->ReleaseByteArrayElements(data, bytes, JNI_ABORT);
    LOGI("ROM carregada: %d bytes", length);
    return JNI_TRUE;
}

JNIEXPORT jboolean JNICALL
Java_com_example_helloworld_emulator_Chip8JNI_nativeStep(JNIEnv*, jobject, jint cycles) {
    if (!gChip8) return JNI_FALSE;
    for (int i = 0; i < cycles; ++i) {
        gChip8->emulateCycle();
    }
    return JNI_TRUE;
}

JNIEXPORT void JNICALL
Java_com_example_helloworld_emulator_Chip8JNI_nativeGetPixels(JNIEnv* env, jobject, jintArray outPixels) {
    if (!gChip8) return;
    jint* pixels = env->GetIntArrayElements(outPixels, nullptr);
    memcpy(pixels, gChip8->video, 64 * 32 * sizeof(unsigned int));
    env->ReleaseIntArrayElements(outPixels, pixels, 0);
}

JNIEXPORT void JNICALL
Java_com_example_helloworld_emulator_Chip8JNI_nativeKeyDown(JNIEnv*, jobject, jint chip8Key) {
    if (!gChip8 || chip8Key < 0 || chip8Key > 15) return;
    gChip8->keypad[chip8Key] = 1;
}

JNIEXPORT void JNICALL
Java_com_example_helloworld_emulator_Chip8JNI_nativeKeyUp(JNIEnv*, jobject, jint chip8Key) {
    if (!gChip8 || chip8Key < 0 || chip8Key > 15) return;
    gChip8->keypad[chip8Key] = 0;
}

JNIEXPORT void JNICALL
Java_com_example_helloworld_emulator_Chip8JNI_nativeTickTimers(JNIEnv*, jobject) {
    // timers são decrementados dentro de emulateCycle(), não precisam de tick separado
    // mas o método existe para chamada explícita caso necessário
}

JNIEXPORT jboolean JNICALL
Java_com_example_helloworld_emulator_Chip8JNI_nativeIsSoundActive(JNIEnv*, jobject) {
    if (!gChip8) return JNI_FALSE;
    return gChip8->sound_timer > 0 ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT void JNICALL
Java_com_example_helloworld_emulator_Chip8JNI_nativeReset(JNIEnv*, jobject) {
    gChip8 = std::make_unique<chip8>();
    LOGI("Chip8 resetado");
}

} // extern "C"
