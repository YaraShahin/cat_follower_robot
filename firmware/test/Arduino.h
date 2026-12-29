// Fake Arduino core for test_bridge.cpp
#pragma once
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <cstdint>
#include <string>
#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define PI M_PI
#define constrain(x, a, b) ((x) < (a) ? (a) : (x) > (b) ? (b) : (x))
using std::min;
#define index bridge_index  // index() already exists in the PC libc
inline unsigned long now = 0;
inline int pins[20];
inline unsigned long millis() { return now; }
void pinMode(int, int) {}
void digitalWrite(int p, int v) { pins[p] = v; }
void analogWrite(int p, int v) { pins[p] = v; }
int digitalRead(int p) { return pins[p]; }
int analogRead(int p) { return pins[p]; }
void delayMicroseconds(int) {}
long pulseIn(int, int) { return 0; }
inline struct {
  std::string in, out;
  void begin(long) {}
  int available() { return in.size(); }
  char read() { char c = in[0]; in.erase(0, 1); return c; }
  void print(const char *s) { out += s; }
  void print(long v) { out += std::to_string(v); }
  template <class T> void println(T v) { print(v); out += "\r\n"; }
} Serial;
