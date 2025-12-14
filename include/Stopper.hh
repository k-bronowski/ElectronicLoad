#ifndef STOPPER_HH
#define STOPPER_HH

class Stopper {
public:
    Stopper();
    void engage();
    void release();
    bool isEngaged() const;

private:
    bool engaged;
};

#endif // STOPPER_HH