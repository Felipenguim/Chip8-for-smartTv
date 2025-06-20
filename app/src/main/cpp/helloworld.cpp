#include <jni.h>
#include <memory>

extern "C"{
    JNIEXPORT jstring JNICALL
    Java_com_example_helloworld_cFuncs_Greetins_hello(JNIEnv *env, jobject thiz){
        char* hello = "Integração com C";
        return (*env).NewStringUTF(hello);
    }
}
