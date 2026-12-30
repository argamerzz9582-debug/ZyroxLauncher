#include <jni.h>
#include <sys/types.h>
#include <stdbool.h>
#include <unistd.h>
#include <pthread.h>
#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

//
// Created by maks on 17.02.21.
//

static int pfd[2];
static pthread_t logger;
static jmethodID logger_onEventLogged;
static jobject logListener = NULL;
static int latestlog_fd = -1;
static pthread_mutex_t log_mutex = PTHREAD_MUTEX_INITIALIZER;


static bool containsSensitiveToken(const char* buf) {
    return strstr(buf, "Session ID is") != NULL
            || strstr(buf, "--accessToken") != NULL
            || strstr(buf, "access_token") != NULL
            || strstr(buf, "Authorization: Bearer") != NULL;
}

static bool recordBuffer(char* buf, ssize_t len) {
    if(containsSensitiveToken(buf)) return false;
    pthread_mutex_lock(&log_mutex);
    if(latestlog_fd != -1) {
        write(latestlog_fd, buf, len);
        fdatasync(latestlog_fd);
    }
    pthread_mutex_unlock(&log_mutex);
    return true;
}

static void *logger_thread(void* param) {
    JNIEnv *env;
    jstring writeString;
    JavaVM* dvm = (JavaVM*) param;
    (*dvm)->AttachCurrentThread(dvm, &env, NULL);
    ssize_t  rsize;
    char buf[2050];
    while((rsize = read(pfd[0], buf, sizeof(buf)-1)) > 0) {
        buf[rsize] = 0x00; // null-terminate before substring scanning
        bool shouldRecordString = recordBuffer(buf, rsize); //record with newline in latestlog
        if(rsize > 0 && buf[rsize-1]=='\n') {
            rsize=rsize-1; //truncate
        }
        buf[rsize]=0x00;
        if(shouldRecordString) {
            jobject localListener = NULL;
            jmethodID onEvent = NULL;
            pthread_mutex_lock(&log_mutex);
            if(logListener != NULL && logger_onEventLogged != NULL) {
                localListener = (*env)->NewLocalRef(env, logListener);
                onEvent = logger_onEventLogged;
            }
            pthread_mutex_unlock(&log_mutex);
            if(localListener != NULL) {
                writeString = (*env)->NewStringUTF(env, buf); //send to app without newline
                if(writeString != NULL) {
                    (*env)->CallVoidMethod(env, localListener, onEvent, writeString);
                    if((*env)->ExceptionCheck(env)) (*env)->ExceptionClear(env);
                    (*env)->DeleteLocalRef(env, writeString);
                }
                (*env)->DeleteLocalRef(env, localListener);
            }
        }
    }
    (*dvm)->DetachCurrentThread(dvm);
    return NULL;
}


JNIEXPORT void JNICALL
Java_git_artdeell_mojo_Logger_begin(JNIEnv *env, __attribute((unused)) jclass clazz, jstring logPath) {
    pthread_mutex_lock(&log_mutex);
    if(latestlog_fd != -1) {
        int localfd = latestlog_fd;
        latestlog_fd = -1;
        close(localfd);
    }
    pthread_mutex_unlock(&log_mutex);
    if(logger_onEventLogged == NULL) {
        jclass eventLogListener = (*env)->FindClass(env, "git/artdeell/mojo/Logger$eventLogListener");
        logger_onEventLogged = (*env)->GetMethodID(env, eventLogListener, "onEventLogged", "(Ljava/lang/String;)V");
    }
    jclass ioeClass = (*env)->FindClass(env, "java/io/IOException");


    setvbuf(stdout, 0, _IOLBF, 0); // make stdout line-buffered
    setvbuf(stderr, 0, _IONBF, 0); // make stderr unbuffered

    /* create the pipe and redirect stdout and stderr */
    pipe(pfd);
    dup2(pfd[1], 1);
    dup2(pfd[1], 2);

    /* open latestlog.txt for writing */
    const char* logFilePath = (*env)->GetStringUTFChars(env, logPath, NULL);
    int new_fd = open(logFilePath, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    int openErrno = errno;
    (*env)->ReleaseStringUTFChars(env, logPath, logFilePath);
    if(new_fd == -1) {
        (*env)->ThrowNew(env, ioeClass, strerror(openErrno));
        return;
    }
    pthread_mutex_lock(&log_mutex);
    latestlog_fd = new_fd;
    pthread_mutex_unlock(&log_mutex);

    JavaVM* vm = NULL;
    (*env)->GetJavaVM(env, &vm);

    /* spawn the logging thread */
    int result = pthread_create(&logger, 0, logger_thread, vm);
    if(result != 0) {
        pthread_mutex_lock(&log_mutex);
        if(latestlog_fd == new_fd) {
            latestlog_fd = -1;
            close(new_fd);
        }
        pthread_mutex_unlock(&log_mutex);
        (*env)->ThrowNew(env, ioeClass, strerror(result));
        return;
    }
    pthread_detach(logger);
}

JNIEXPORT void JNICALL Java_git_artdeell_mojo_Logger_appendToLog(JNIEnv *env, __attribute((unused)) jclass clazz, jstring text) {
    if(text == NULL) return;
    jsize appendStringLength = (*env)->GetStringUTFLength(env, text);
    char* newChars = (char*) malloc((size_t)appendStringLength + 2);
    if(newChars == NULL) return;
    (*env)->GetStringUTFRegion(env, text, 0, (*env)->GetStringLength(env, text), newChars);
    newChars[appendStringLength] = '\n';
    newChars[appendStringLength+1] = 0;
    bool shouldRecord = recordBuffer(newChars, appendStringLength+1);
    free(newChars);
    if(shouldRecord) {
        jobject localListener = NULL;
        jmethodID onEvent = NULL;
        pthread_mutex_lock(&log_mutex);
        if(logListener != NULL && logger_onEventLogged != NULL) {
            localListener = (*env)->NewLocalRef(env, logListener);
            onEvent = logger_onEventLogged;
        }
        pthread_mutex_unlock(&log_mutex);
        if(localListener != NULL) {
            (*env)->CallVoidMethod(env, localListener, onEvent, text);
            if((*env)->ExceptionCheck(env)) (*env)->ExceptionClear(env);
            (*env)->DeleteLocalRef(env, localListener);
        }
    }
}

JNIEXPORT void JNICALL
Java_git_artdeell_mojo_Logger_setLogListener(JNIEnv *env, __attribute((unused)) jclass clazz, jobject log_listener) {
    pthread_mutex_lock(&log_mutex);
    jobject logListenerLocal = logListener;
    if(log_listener == NULL) {
        logListener = NULL;
    }else{
        logListener = (*env)->NewGlobalRef(env, log_listener);
    }
    pthread_mutex_unlock(&log_mutex);
    if(logListenerLocal != NULL) (*env)->DeleteGlobalRef(env, logListenerLocal);
}