#ifndef RINGKEYVALUEMAP_H
#define RINGKEYVALUEMAP_H


#include "general.h"
#include "qtypes.h"
#include <QBitArray>


template<typename Value>
class RingKeyValueMap
{
public:
    RingKeyValueMap();
    RingKeyValueMap(qsizetype capacity);
    ~RingKeyValueMap();
    RingKeyValueMap(const RingKeyValueMap &);
    RingKeyValueMap& operator=(const RingKeyValueMap&);
    
    void resize(qsizetype capacity);                //设置缓冲区大小
    void setValueAt(qsizetype key,Value value);     //写入
    bool contains(qsizetype key) const;             //检查是否包含
    Value valueAt(qsizetype key) const;             //读取
    void remove(qsizetype key);                     //删除指定元素
    
private:
    qsizetype indexOf(qsizetype key) const;         //获取key对应的index
    
private:
    Value *data = nullptr;
    qsizetype capacity = 4096;
    qsizetype start=0;      //注意 start和end指代实际索引而非映射后的，左闭右开，实际区间[start,end)
    qsizetype end=0;
    QBitArray validArray;   //储存是否有某个元素
};




template<typename Value>
inline RingKeyValueMap<Value>::RingKeyValueMap(){
    resize(capacity);
}


template<typename Value>
inline RingKeyValueMap<Value>::RingKeyValueMap(qsizetype capacity){
    resize(capacity);
}


template<typename Value>
inline RingKeyValueMap<Value>::~RingKeyValueMap(){
    if(data){
        delete[] data;
        data=nullptr;
    }
}


template<typename Value>
inline RingKeyValueMap<Value>::RingKeyValueMap(const RingKeyValueMap &that){
    this->capacity=that.capacity;
    if(that.data){
        data = new Value[that.capacity];
        for(qsizetype i=0;i<that.capacity;i++){
            data[i]=that.data[i];
        }
    }
    this->end=that.end;
    this->start=that.start;
    this->validArray=that.validArray;
}

template<typename Value>
inline RingKeyValueMap<Value> &RingKeyValueMap<Value>::operator=(const RingKeyValueMap &that){
    if(this==&that)return *this;
    this->capacity=that.capacity;
    if(data){
        delete[] data;
        data=nullptr;
    }
    if(that.data){
        data = new Value[that.capacity];
        for(qsizetype i=0;i<that.capacity;i++){
            data[i]=that.data[i];
        }
    }
    this->end=that.end;
    this->start=that.start;
    this->validArray=that.validArray;
    return *this;
}


template<typename Value>
inline void RingKeyValueMap<Value>::resize(qsizetype capacity){
    if(!(capacity > 0 && (capacity & (capacity - 1)) == 0)){    //capacity不是2的正整数次方
        ncritical<<"Invalid capacity "<<capacity<<" . Capacity must be a power of 2 .";
        return;
    }
    if(data){
        delete[] data;
        data=nullptr;
    }
    data = new Value[capacity];
    validArray.resize(capacity);
    validArray.fill(0);
    start=end=0;
    this->capacity=capacity;
}


template<typename Value>
inline void RingKeyValueMap<Value>::setValueAt(qsizetype key, Value value){
    if(key<0 || !data){
        ncritical<<"setValue failed.key="<<key<<",data="<<data;
        return;
    }
    qsizetype idx = indexOf(key);
    auto oldStart=start,oldEnd=end;//拓充前的start/end
    //处理边界拓充，删除旧元素
    if(key>end){
        end=key+1;
        if(end-start>capacity){ //超过了最大容纳极限。end,start左闭右开，因此end-start==capacity实际上是容器刚好满
            start=end-capacity;//设置新的start
            //删除旧元素
            //由于start改变，处于[oldStart,start)区间的元素将被删除
            for(auto i=oldStart;i<start;++i){
                validArray.clearBit(indexOf(i));//使其无效
            }
        }
    }
    if(key<start){
        start=key;
        if(end-start>capacity){
            end=start+capacity;
            //删除[end,oldEnd)中的元素
            for(auto i=end;i<oldEnd;++i){
                validArray.clearBit(indexOf(i));
            }
        }
    }
    
    data[idx]=value;
    validArray.setBit(idx);
}


template<typename Value>
inline bool RingKeyValueMap<Value>::contains(qsizetype key) const{
    if(!data){
        return false;
    }
    if(key<start||key>=end){
        return false;
    }
    return validArray.at(indexOf(key));
}


template<typename Value>
inline Value RingKeyValueMap<Value>::valueAt(qsizetype key) const{
    if(!contains(key)){
        return Value();
    }
    return data[indexOf(key)];
}


template<typename Value>
inline void RingKeyValueMap<Value>::remove(qsizetype key){
    if(!data || key<start || key>=end) return;
    validArray.clearBit(indexOf(key));
}


template<typename Value>
inline qsizetype RingKeyValueMap<Value>::indexOf(qsizetype key) const{
    return key & (capacity-1);
}

#endif // RINGKEYVALUEMAP_H
