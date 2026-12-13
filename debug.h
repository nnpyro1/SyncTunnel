#ifndef DEBUG_H
#define DEBUG_H

#include <QApplication>


class WrappedQApplication : public QApplication
{
public:
    WrappedQApplication(int &argc,char **argv,int flags = ApplicationFlags);
    void setWorkThread(QThread *workThread);    //设置拦截/捕获的工作线程
protected:
    bool notify(QObject *receiver,QEvent *event) override;
private:
    QThread *workThread;        //关注的工作线程
};


#ifdef TRACY_ENABLE
void TracySetTargetThread(void *);
#endif
#endif // DEBUG_H
