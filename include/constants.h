#pragma once

#include <Arduino.h>

enum AppState {
  STATE_EDITOR,
  STATE_MENU,
  STATE_RECORDS_LIST,
  STATE_RECORD_DETAIL,
  STATE_WIFI_PORTAL
};

#define NTP_SERVER "pool.ntp.org"
#define TZ_INFO "UTC-8"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

const int DOT_PIN = 1;
const int DASH_PIN = 0;
const int BUZZER_PIN = 10;

const int CHARS_PER_LINE = 25;
const int MAX_VISIBLE_LINES = 7;

const unsigned int SIDETONE_FREQ = 700;
const unsigned int LETTER_SPACE_FREQ = 2000;
const unsigned int WORD_SPACE_FREQ = 1500;
const unsigned int ERROR_FREQ = 400;
const unsigned int BACKSPACE_FREQ = 1200;

const unsigned long BEEP_DOT_MS = 100;
const unsigned long BEEP_DASH_MS = 200;
const unsigned long BEEP_SPACE_MS = 50;
const unsigned long BEEP_ERROR_MS = 150;
const unsigned long BEEP_BACKSPACE_MS = 40;
const unsigned long HOLD_SEND_MS = 1000;
const unsigned long HOLD_CLEAR_MS = 3000;
const unsigned long DEBOUNCE_MS = 12;
const unsigned long OVERLAP_THRESHOLD_MS = 40;

#define MORSE_COUNT 56
const struct {
  uint16_t code;
  const char *output;
} MORSE_TABLE[MORSE_COUNT] = {
    {5, "A"},   {24, "B"},  {26, "C"},  {12, "D"},  {2, "E"},   {18, "F"},
    {14, "G"},  {16, "H"},  {4, "I"},   {23, "J"},  {13, "K"},  {20, "L"},
    {7, "M"},   {6, "N"},   {15, "O"},  {22, "P"},  {29, "Q"},  {10, "R"},
    {8, "S"},   {3, "T"},   {9, "U"},   {17, "V"},  {11, "W"},  {25, "X"},
    {27, "Y"},  {28, "Z"},  {63, "0"},  {47, "1"},  {39, "2"},  {35, "3"},
    {33, "4"},  {32, "5"},  {48, "6"},  {56, "7"},  {60, "8"},  {62, "9"},
    {85, "."},  {115, ","}, {76, "?"},  {50, "/"},  {90, "@"},  {94, "'"},
    {107, "!"}, {54, "("},  {109, ")"}, {40, "&"},  {120, ":"}, {106, ";"},
    {49, "="},  {42, "+"},  {97, "-"},  {82, "\""}, {77, "_"},  {137, "$"},
    {21, "\n"}};
