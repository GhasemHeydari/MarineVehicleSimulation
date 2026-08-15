#include "Timer.h"

Timer::Timer(int firstDurationInMinute, int secondDurationInMinute)
{
  firstSeconds      = firstDurationInMinute * 60;
  secondSeconds     = secondDurationInMinute * 60;
  allSeconds        = firstSeconds + secondSeconds;
  counter           = 0;
}

bool Timer::stopWatch(bool firstFlag, bool secondFlag)
{
  bool flag = 0;


  if (counter <= firstSeconds){
      flag = firstFlag;
    }
  else if (counter > firstSeconds && counter < (allSeconds)){
      flag = secondFlag;
    }
  else{
      counter = 0;
    }

  counter++;

  return flag;
}
