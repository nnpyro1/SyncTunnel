#ifndef WRAPPEDQAPPLICATION_H
#define WRAPPEDQAPPLICATION_H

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

#endif // WRAPPEDQAPPLICATION_H
