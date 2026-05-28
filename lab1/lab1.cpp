#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdint>

using namespace std;

// Циклічний зсув вліво
uint32_t leftRotate(uint32_t value, uint32_t bits) {
    return (value << bits) | (value >> (32 - bits));
}

// Функція обчислення SHA-1
string sha1(const string& input) {
    vector<uint8_t> message(input.begin(), input.end());

    // Початкова довжина повідомлення у бітах
    uint64_t originalBitLength = message.size() * 8;

    // Додаємо біт 1, тобто байт 10000000
    message.push_back(0x80);

    // Доповнюємо нулями, поки довжина не стане 448 mod 512
    while ((message.size() % 64) != 56) {
        message.push_back(0x00);
    }

    // Додаємо початкову довжину повідомлення у вигляді 64-бітного числа
    for (int i = 7; i >= 0; i--) {
        message.push_back((originalBitLength >> (i * 8)) & 0xFF);
    }

    // Початкові значення хешу
    uint32_t h0 = 0x67452301;
    uint32_t h1 = 0xEFCDAB89;
    uint32_t h2 = 0x98BADCFE;
    uint32_t h3 = 0x10325476;
    uint32_t h4 = 0xC3D2E1F0;

    // Обробка кожного 512-бітного блоку
    for (size_t chunk = 0; chunk < message.size(); chunk += 64) {
        uint32_t w[80];

        // Перші 16 слів формуються безпосередньо з блоку
        for (int i = 0; i < 16; i++) {
            w[i] = (message[chunk + i * 4] << 24) |
                   (message[chunk + i * 4 + 1] << 16) |
                   (message[chunk + i * 4 + 2] << 8) |
                   (message[chunk + i * 4 + 3]);
        }

        // Розширення 16 слів до 80
        for (int i = 16; i < 80; i++) {
            w[i] = leftRotate(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        }

        // Робочі змінні
        uint32_t a = h0;
        uint32_t b = h1;
        uint32_t c = h2;
        uint32_t d = h3;
        uint32_t e = h4;

        // Основний цикл із 80 раундів
        for (int i = 0; i < 80; i++) {
            uint32_t f;
            uint32_t k;

            if (i < 20) {
                f = (b & c) | ((~b) & d);
                k = 0x5A827999;
            } else if (i < 40) {
                f = b ^ c ^ d;
                k = 0x6ED9EBA1;
            } else if (i < 60) {
                f = (b & c) | (b & d) | (c & d);
                k = 0x8F1BBCDC;
            } else {
                f = b ^ c ^ d;
                k = 0xCA62C1D6;
            }

            uint32_t temp = leftRotate(a, 5) + f + e + k + w[i];

            e = d;
            d = c;
            c = leftRotate(b, 30);
            b = a;
            a = temp;
        }

        // Додаємо результат обробки блоку до поточного хешу
        h0 += a;
        h1 += b;
        h2 += c;
        h3 += d;
        h4 += e;
    }

    // Формування фінального хешу у шістнадцятковому вигляді
    stringstream result;
    result << hex << setfill('0')
           << setw(8) << h0
           << setw(8) << h1
           << setw(8) << h2
           << setw(8) << h3
           << setw(8) << h4;

    return result.str();
}

int main() {
    string text;

    cout << "Enter text: ";
    getline(cin, text);

    string hash = sha1(text);

    cout << "SHA-1 hash: " << hash << endl;

    return 0;
}