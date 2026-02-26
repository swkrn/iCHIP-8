#include <jni.h>

#include "chip8.hh"

Chip8 *chip8 = nullptr;

extern "C"
{
JNIEXPORT void JNICALL
Java_swkrn_ichip_18_Emulator_createEmulator(
        JNIEnv *env,
        jobject
) {
    if (!chip8) {
        chip8 = new Chip8();
    }
}

JNIEXPORT void JNICALL
Java_swkrn_ichip_18_Emulator_loadRomBytes(
        JNIEnv *env,
        jobject,
        jbyteArray data
) {
    if (!chip8)
        return;

    jsize size = env->GetArrayLength(data);
    jbyte* buffer = env->GetByteArrayElements(data, nullptr);

    chip8->LoadRomBytes(
        reinterpret_cast<uint8_t*>(buffer),
        size
    );

    env->ReleaseByteArrayElements(data, buffer, JNI_ABORT);
}


JNIEXPORT void JNICALL
Java_swkrn_ichip_18_Emulator_start(
        JNIEnv *env,
        jobject
) {
    if (!chip8)
        return;

    chip8->Start();
}

JNIEXPORT void JNICALL
Java_swkrn_ichip_18_Emulator_stop(
        JNIEnv *env,
        jobject
) {
    if (!chip8)
        return;

    chip8->Stop();
}

JNIEXPORT jboolean JNICALL
Java_swkrn_ichip_18_Emulator_isPlaySound(
        JNIEnv *env,
        jobject
) {
    if (!chip8)
        return JNI_FALSE;

    return chip8->IsPlaySound() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT void JNICALL
Java_swkrn_ichip_18_Emulator_setKeyboard(
        JNIEnv *env,
        jobject,
        jbyte keycode,
        jboolean pressed
) {
    if (!chip8)
        return;

    chip8->keyboard[keycode] = pressed == JNI_TRUE;
}
JNIEXPORT jobject JNICALL
Java_swkrn_ichip_18_Emulator_getFrameBuffer(
        JNIEnv *env,
        jobject
) {
    if (!chip8)
        return nullptr;

    bool *buffer = chip8->GetScreenPixels();
    const int size = SCREEN_WIDTH * SCREEN_HEIGHT;
    return env->NewDirectByteBuffer(buffer, size);
}

}

