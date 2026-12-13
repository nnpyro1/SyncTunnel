#include "debug.h"
#include "qthread.h"
#include <tracy/Tracy.hpp>
#include <QMetaEnum>


WrappedQApplication::WrappedQApplication(int &argc,char **argv,int flags) : QApplication(argc,argv,flags) { }

void WrappedQApplication::setWorkThread(QThread *workThread){
    this->workThread=workThread;
}


bool WrappedQApplication::notify(QObject *receiver, QEvent *event){
#if defined(TRACY_ENABLE) && 1
    if(workThread&&QThread::currentThread()==workThread){
        ZoneScopedNC("处理事件",0xFFCCCCCC);
        auto a=QMetaEnum::fromType<QEvent::Type>().valueToKey(event->type());
        ZoneNameF("%s %s",receiver==nullptr?"?":receiver->objectName().toUtf8().constData(),a==nullptr?"?":a);
        return QApplication::notify(receiver,event);
    }
#endif
    return QApplication::notify(receiver,event);
}


#ifdef TRACY_ENABLE
// tracy_new_delete.cpp —— 加进 SOURCES;全工程已 TRACY_ENABLE
#include <new>
#include <cstddef>

static void *targetThread;
void TracySetTargetThread(void *target){
    targetThread=target;
}
// void* operator new(std::size_t n) {
//     void* p = std::malloc(n ? n : 1);
//     if (!p) throw std::bad_alloc();
//     if(targetThread==QThread::currentThread())TracyAlloc(p, n);
//     return p;
// }
// void operator delete(void* p) noexcept {
//     if (p) { if(targetThread==QThread::currentThread())TracyFree(p); std::free(p); }
// }
// void* operator new[](std::size_t n) {
//     void* p = std::malloc(n ? n : 1);
//     if (!p) throw std::bad_alloc();
//     if(targetThread==QThread::currentThread())TracyAlloc(p, n);
//     return p;
// }
// void operator delete[](void* p) noexcept {
//     if (p) { if(targetThread==QThread::currentThread())TracyFree(p); std::free(p); }
// }
// // C++20:带对齐 + sized delete
// void* operator new(std::size_t n, std::align_val_t) {
//     void* p = std::malloc(n ? n : 1);
//     if (!p) throw std::bad_alloc();
//     if(targetThread==QThread::currentThread())TracyAlloc(p, n);
//     return p;
// }
// void operator delete(void* p, std::align_val_t) noexcept { if (p){ if(targetThread==QThread::currentThread())TracyFree(p); std::free(p);} }
// void operator delete[](void* p, std::align_val_t) noexcept { if (p){ if(targetThread==QThread::currentThread())TracyFree(p); std::free(p);} }
// void operator delete(void* p, std::size_t) noexcept { if (p){ if(targetThread==QThread::currentThread())TracyFree(p); std::free(p);} }
// void operator delete[](void* p, std::size_t) noexcept { if (p){ if(targetThread==QThread::currentThread())TracyFree(p); std::free(p);} }

#endif
