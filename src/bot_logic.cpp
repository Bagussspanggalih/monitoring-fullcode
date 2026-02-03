#include <Arduino.h>
#include <UniversalTelegramBot.h>
#include "sensors.h"
#include "secrets.h"

void handleNewMessages(int numNewMessages, UniversalTelegramBot& bot) {
  for (int i = 0; i < numNewMessages; i++) {
    String chat_id = String(bot.messages[i].chat_id);
    String text = bot.messages[i].text;
    String from_name = bot.messages[i].from_name;

    // Debug di Serial Monitor (Biar tau siapa yang chat)
    Serial.print("Pesan dari: "); Serial.print(from_name);
    Serial.print(" (ID: "); Serial.print(chat_id);
    Serial.print(") -> Isi: "); Serial.println(text);

    // --- BAGIAN GEMBOK SUDAH DIHAPUS ---
    // Sekarang semua orang bisa mengakses logika di bawah ini
    
    // 1. MENU UTAMA
    if (text == "/start" || text == "/menu") {
      String welcome = "Halo " + from_name + "!\nSelamat datang di Bot Monitoring KKN-CLARIMON.\nSilakan pilih menu:";
      String keyboardJson = "[[\"Cek pH\", \"Cek Suhu\"]]";
      bot.sendMessageWithReplyKeyboard(chat_id, welcome, "", keyboardJson, true);
    }
    
    // 2. CEK PH
    else if (text == "Cek pH") {
      String balasan = "💧 Status Air:\n";
      balasan += "Nilai pH: " + String(sharedPH, 2);
      
      if(sharedPH < 6.5) balasan += " (Terlalu ASAM ⚠️)";
      else if(sharedPH > 8.5) balasan += " (Terlalu BASA ⚠️)";
      else balasan += " (Normal ✅)";
      
      bot.sendMessage(chat_id, balasan, "");
    }
    
    // 3. CEK SUHU
    else if (text == "Cek Suhu") {
      String balasan = "🌡️ Status Suhu:\n";
      
      if (sharedTemp == -999) {
          balasan += "Sensor Error / Tidak Terbaca ❌";
      } else {
          balasan += "Suhu Air: " + String(sharedTemp, 1) + "°C";
          if(sharedTemp > 30) balasan += " (Panas ⚠️)";
          else balasan += " (Normal ✅)";
      }
      
      bot.sendMessage(chat_id, balasan, "");
    }
    
    // 4. PESAN TIDAK DIKENAL
    else {
      bot.sendMessage(chat_id, "Perintah tidak dikenal. Klik /menu", "");
    }
  }
}