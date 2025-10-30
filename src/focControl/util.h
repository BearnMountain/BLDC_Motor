#ifndef __UTIL_H_
#define __UTIL_H_

#define SIN_TABLE_SIZE 1024
extern const float SIN_TABLE[SIN_TABLE_SIZE + 1];

float fastsin(float angle);
float fastcos(float angle);
float constrain(float value, float min, float max);

#endif
