#include "Sequence.h"
#include <memory>

void Sequence::start()
{
    if (isRunning__) return;
    isRunning__ = true;

    elapsed__ = 0.f;
    current__ = 0;
}

void Sequence::update(float _Dt)
{
    if (!isRunning__) return;
    if (current__ >= taskQue__.size()) {
        isRunning__ = false;
        return;
    }

    auto &task  = taskQue__[current__];
    auto  delay = task->getDelay();
    if (delay > 0.f) {
        elapsed__ += _Dt;
        if (elapsed__ >= delay) {
            elapsed__ = 0.f;
            bool ret  = task->isValid() ? task->excute() : false;
            if (ret) {
                current__++;
                update(0.f);  // 继续执行下一个任务,不留到下一帧
            }
        }
    }
    else {
        bool ret = task->isValid() ? task->excute() : false;
        if (ret) {
            current__++;
            update(0.f);  // 继续执行下一个任务,不留到下一帧
        }
    }
}

Sequence &Sequence::when(Sequence::Condition _Con)
{
    auto task = std::make_unique<Sequence::ConditionTask>(std::move(_Con));
    taskQue__.push_back(std::move(task));
    return *this;
}

Sequence &Sequence::then(Sequence::Task _Task)
{
    auto task = std::make_unique<Sequence::NomalTask>(std::move(_Task));
    taskQue__.push_back(std::move(task));
    return *this;
}

Sequence &Sequence::wait(float _Delay)
{
    auto task = std::make_unique<Sequence::TaskBase>(_Delay);
    taskQue__.push_back(std::move(task));
    return *this;
}

void Sequence::clear()
{
    taskQue__.clear();
    isRunning__ = false;
    current__   = 0;
    elapsed__   = 0.f;
}