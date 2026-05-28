#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdint>
#include <stdexcept>

using namespace std;

using Byte = uint8_t;
using Block = array<Byte, 16>;
using Key = array<Byte, 16>;

// S-блоки Lucifer: 4 біти на вході -> 4 біти на виході
const Byte S0[16] = {
    3, 4, 7, 9,
    14, 12, 13, 10,
    15, 6, 11, 2,
    5, 8, 0, 1
};

const Byte S1[16] = {
    14, 3, 12, 6,
    7, 8, 0, 1,
    4, 11, 13, 15,
    9, 5, 2, 10
};

// Маски для роботи з бітами одного байта
const Byte SMASK[8] = {
    128, 64, 32, 16, 8, 4, 2, 1
};

// Таблиця розсіювання бітів між байтами половини блоку
const Byte DP[8][8] = {
    {7, 6, 2, 1, 5, 0, 3, 4},
    {0, 7, 3, 2, 6, 1, 4, 5},
    {1, 0, 4, 3, 7, 2, 5, 6},
    {2, 1, 5, 4, 0, 3, 6, 7},
    {3, 2, 6, 5, 1, 4, 7, 0},
    {4, 3, 7, 6, 2, 5, 0, 1},
    {5, 4, 0, 7, 3, 6, 1, 2},
    {6, 5, 1, 0, 4, 7, 2, 3}
};

// Перестановка бітів у межах одного байта
Byte pbox(Byte value) {
    return static_cast<Byte>(
        ((value & 0x01) << 1) |
        ((value & 0x02) >> 1) |
        ((value & 0x04) << 4) |
        ((value & 0x08) << 2) |
        ((value & 0x10) >> 1) |
        ((value & 0x20) << 2) |
        ((value & 0x40) >> 4) |
        ((value & 0x80) >> 3)
    );
}

// Перетворення введеного ключа у 16 байтів
Key makeKey(const string& keyText) {
    Key key{};

    for (size_t i = 0; i < 16 && i < keyText.size(); i++) {
        key[i] = static_cast<Byte>(keyText[i]);
    }

    return key;
}

// Один блок Lucifer: шифрування або розшифрування
void luciferBlock(Block& block, const Key& key, bool decrypt) {
    int h0 = 0;  // ліва половина
    int h1 = 8;  // права половина

    int keyIndex = decrypt ? 8 : 0;

    for (int round = 0; round < 16; round++) {
        if (decrypt) {
            keyIndex = (keyIndex + 1) & 0x0F;
        }

        Byte keySelector = key[keyIndex];

        for (int j = 0; j < 8; j++) {
            Byte currentByte = block[h1 + j];
            Byte value;

            // Вибір порядку S-блоків залежно від біта ключа
            if (keySelector & SMASK[j]) {
                value = static_cast<Byte>(
                    (S0[(currentByte >> 4) & 0x0F] << 4) |
                    S1[currentByte & 0x0F]
                );
            } else {
                value = static_cast<Byte>(
                    (S0[currentByte & 0x0F] << 4) |
                    S1[(currentByte >> 4) & 0x0F]
                );
            }

            // Накладання ключа і перестановка бітів
            value = pbox(static_cast<Byte>(value ^ key[keyIndex]));

            // Розсіювання бітів у другій половині блоку через XOR
            for (int bit = 0; bit < 8; bit++) {
                if (value & SMASK[bit]) {
                    block[h0 + DP[j][bit]] ^= SMASK[bit];
                }
            }

            if (j < 7 || decrypt) {
                keyIndex = (keyIndex + 1) & 0x0F;
            }
        }

        // Віртуальна перестановка половин
        swap(h0, h1);
    }

    // Фінальна реальна перестановка половин
    for (int i = 0; i < 8; i++) {
        swap(block[i], block[i + 8]);
    }
}

// Доповнення тексту до кратності 16 байтам
vector<Byte> addPadding(const string& text) {
    vector<Byte> data(text.begin(), text.end());

    size_t padding = 16 - (data.size() % 16);
    if (padding == 0) {
        padding = 16;
    }

    for (size_t i = 0; i < padding; i++) {
        data.push_back(static_cast<Byte>(padding));
    }

    return data;
}

// Видалення padding після розшифрування
void removePadding(vector<Byte>& data) {
    if (data.empty()) {
        throw runtime_error("Incorrect decrypted data");
    }

    Byte padding = data.back();

    if (padding == 0 || padding > 16 || padding > data.size()) {
        throw runtime_error("Incorrect padding");
    }

    for (size_t i = 0; i < padding; i++) {
        if (data[data.size() - 1 - i] != padding) {
            throw runtime_error("Incorrect padding");
        }
    }

    data.resize(data.size() - padding);
}

// Переведення байтів у hex-рядок
string toHex(const vector<Byte>& data) {
    stringstream ss;

    ss << hex << setfill('0');

    for (Byte b : data) {
        ss << setw(2) << static_cast<int>(b);
    }

    return ss.str();
}

// Шифрування тексту
vector<Byte> encryptLucifer(const string& text, const Key& key) {
    vector<Byte> data = addPadding(text);

    for (size_t i = 0; i < data.size(); i += 16) {
        Block block{};

        for (int j = 0; j < 16; j++) {
            block[j] = data[i + j];
        }

        luciferBlock(block, key, false);

        for (int j = 0; j < 16; j++) {
            data[i + j] = block[j];
        }
    }

    return data;
}

// Розшифрування
string decryptLucifer(vector<Byte> encryptedData, const Key& key) {
    if (encryptedData.size() % 16 != 0) {
        throw runtime_error("Ciphertext size must be multiple of 16 bytes");
    }

    for (size_t i = 0; i < encryptedData.size(); i += 16) {
        Block block{};

        for (int j = 0; j < 16; j++) {
            block[j] = encryptedData[i + j];
        }

        luciferBlock(block, key, true);

        for (int j = 0; j < 16; j++) {
            encryptedData[i + j] = block[j];
        }
    }

    removePadding(encryptedData);

    return string(encryptedData.begin(), encryptedData.end());
}

int main() {
    string text;
    string keyText;

    cout << "Enter text: ";
    getline(cin, text);

    cout << "Enter key up to 16 characters: ";
    getline(cin, keyText);

    Key key = makeKey(keyText);

    vector<Byte> encrypted = encryptLucifer(text, key);
    string decrypted = decryptLucifer(encrypted, key);

    cout << "\nEncrypted text in HEX:" << endl;
    cout << toHex(encrypted) << endl;

    cout << "\nDecrypted text:" << endl;
    cout << decrypted << endl;

    return 0;
}