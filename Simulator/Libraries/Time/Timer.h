#ifndef TIMER_H
#define TIMER_H


class Timer
{
public:
  Timer(int firstDurationInMinute, int secondDurationInMinute);

public:
  bool stopWatch(bool firstFlag, bool secondFlag);

private:
  int allSeconds;
  int firstSeconds;
  int secondSeconds;
  int counter;
};

#endif // TIMER_H
