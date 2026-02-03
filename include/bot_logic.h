#ifndef BOT_LOGIC_H
#define BOT_LOGIC_H

#include <Arduino.h>
#include <UniversalTelegramBot.h>

// Deklarasi fungsi agar bisa dipanggil oleh main.cpp
void handleNewMessages(int numNewMessages, UniversalTelegramBot& bot);

#endif