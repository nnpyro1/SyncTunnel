#include "wrappedqapplication.h"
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
