#pragma once

#include <cstddef>
#include <memory>
#include <vector>
#include <functional>
#include <iostream>

class Sequence final
{
public:
    using Condition = std::function<bool()>;
    using Task      = std::function<void()>;

    Sequence()            = default;
    Sequence(Sequence &&) = delete;

    void start();
    void update(float _Dt);
    void clear();
    bool isRunning() const { return isRunning__; }

    Sequence &when(Condition _Condition);
    Sequence &then(Task _Task);
    Sequence &wait(float _Delay);

private:
    class TaskBase
    {
    protected:
        float delay = 0.0f;

    public:
        using Ptr  = std::unique_ptr<TaskBase>;
        TaskBase() = default;
        TaskBase(float _Delay)
            : delay(_Delay)
        {}
        virtual ~TaskBase() = default;
        virtual bool operator()() { return true; }
        virtual bool excute() { return true; }
        virtual bool isValid() const { return false; }
        float        getDelay() const { return delay; }
    };

    class NomalTask : public TaskBase
    {
    private:
        std::function<void()> task;

    public:
        NomalTask(std::function<void()> _Task)
            : task(std::move(_Task))
        {}
        NomalTask(float _Delay, std::function<void()> _Task)
            : TaskBase(_Delay)
            , task(std::move(_Task))
        {}
        bool excute() override
        {
            task();
            return true;
        }
        bool isValid() const override { return task != nullptr; }
    };

    class ConditionTask : public TaskBase
    {
    private:
        Condition condition;

    public:
        ConditionTask(Condition _Condition)
            : condition(std::move(_Condition))
        {}
        bool excute() override { return condition(); }
        bool isValid() const override { return condition != nullptr; }
    };

    std::vector<TaskBase::Ptr> taskQue__;
    bool                       isRunning__ = false;
    float                      elapsed__   = 0.0f;
    size_t                     current__   = 0;
};