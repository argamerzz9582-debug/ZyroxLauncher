//
// Created by whbex on 20.08.2026.
//

#include <jni.h>

#include "awt.h"

static jclass class_CTCClipboard;
static jmethodID method_putClipboardString;
static jmethodID method_queryClipboardString;
static jmethodID method_SystemClipboardDataReceived;

void register_methods_clipboard(JNIEnv* env) {
    method_queryClipboardString = (*env)->GetStaticMethodID(env, class_AWTBridge, "queryClipboardString", "()V");
    method_putClipboardString = (*env)->GetStaticMethodID(env, class_AWTBridge, "putClipboardString", "(Ljava/lang/String;)V");
}

JNIEXPORT void JNICALL Java_git_artdeell_mojo_awt_AWTBridge_nativeClipboardReceived(JNIEnv *env, jclass clazz, jstring clipboardData, jstring clipboardDataMime) {
    if(method_SystemClipboardDataReceived == NULL || class_CTCClipboard == NULL) return;
    JNIEnv *rt_env = awt_get_runtime_env();
    if (rt_env == NULL) {
        return;
    }
    const char* dataChars = clipboardData != NULL ? (*env)->GetStringUTFChars(env, clipboardData, NULL) : NULL;
    const char* mimeChars = clipboardDataMime != NULL ? (*env)->GetStringUTFChars(env, clipboardDataMime, NULL) : NULL;
    jstring rtData = dataChars != NULL ? (*rt_env)->NewStringUTF(rt_env, dataChars) : NULL;
    jstring rtMime = mimeChars != NULL ? (*rt_env)->NewStringUTF(rt_env, mimeChars) : NULL;
    (*rt_env)->CallStaticVoidMethod(rt_env, class_CTCClipboard, method_SystemClipboardDataReceived, rtData, rtMime);
    if(rtData != NULL) (*rt_env)->DeleteLocalRef(rt_env, rtData);
    if(rtMime != NULL) (*rt_env)->DeleteLocalRef(rt_env, rtMime);
    if(dataChars != NULL) (*env)->ReleaseStringUTFChars(env, clipboardData, dataChars);
    if(mimeChars != NULL) (*env)->ReleaseStringUTFChars(env, clipboardDataMime, mimeChars);
}

JNIEXPORT void JNICALL Java_net_java_openjdk_cacio_ctc_CTCClipboard_nQuerySystemClipboard(JNIEnv *env, jclass clazz) {
    DVMENV_ENTER()
    if(method_SystemClipboardDataReceived == NULL) {
        class_CTCClipboard = (*env)->NewGlobalRef(env, clazz);
        method_SystemClipboardDataReceived = (*env)->GetStaticMethodID(env, clazz, "systemClipboardDataReceived", "(Ljava/lang/String;Ljava/lang/String;)V");
    }
    (*dalvikEnv)->CallStaticVoidMethod(dalvikEnv, class_AWTBridge, method_queryClipboardString);
    DVMENV_EXIT()
}

JNIEXPORT void JNICALL Java_net_java_openjdk_cacio_ctc_CTCClipboard_nPutClipboardData(JNIEnv* env, jclass clazz, jstring clipboardData, jstring clipboardDataMime) {
    DVMENV_ENTER()

    const char* dataChars = (*env)->GetStringUTFChars(env, clipboardData, NULL);
    (*dalvikEnv)->CallStaticVoidMethod(dalvikEnv, class_AWTBridge, method_putClipboardString,
                                       (*dalvikEnv)->NewStringUTF(dalvikEnv, dataChars));
    (*env)->ReleaseStringUTFChars(env, clipboardData, dataChars);
    DVMENV_EXIT()
}

JNIEXPORT void JNICALL Java_com_github_caciocavallosilano_cacio_ctc_CTCClipboard_nQuerySystemClipboard(JNIEnv *env, jclass clazz) {
    Java_net_java_openjdk_cacio_ctc_CTCClipboard_nQuerySystemClipboard(env, clazz);
}

JNIEXPORT void JNICALL Java_com_github_caciocavallosilano_cacio_ctc_CTCClipboard_nPutClipboardData(JNIEnv* env, jclass clazz, jstring clipboardData, jstring clipboardDataMime) {
    Java_net_java_openjdk_cacio_ctc_CTCClipboard_nPutClipboardData(env, clazz, clipboardData, clipboardDataMime);
}


