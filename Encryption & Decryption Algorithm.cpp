#include <iostream>
#include <string>

using namespace std;

// Encryption function
string encryptText(const string& plaintext, const string& key) {
    string encrypted = "";
    int keyLength = key.length();

    for (size_t i = 0; i < plaintext.length(); i++) {
        char plainChar = plaintext[i];
        char keyChar = key[i % keyLength];

        // Keep values within ASCII range (0-127)
        char encryptedChar = (plainChar + keyChar) % 128;
        encrypted += encryptedChar;
    }

    return encrypted;
}

// Decryption function
string decryptText(const string& ciphertext, const string& key) {
    string decrypted = "";
    int keyLength = key.length();

    for (size_t i = 0; i < ciphertext.length(); i++) {
        char cipherChar = ciphertext[i];
        char keyChar = key[i % keyLength];

        // Return original value by subtracting key char, adjusting for negative values
        char decryptedChar = (cipherChar - keyChar + 128) % 128;
        decrypted += decryptedChar;
    }

    return decrypted;
}

int main() {
    string inputText, key, result;
    int choice;

    cout << "=== Encryption / Decryption Program ===" << endl;
    cout << "Enter your key: ";
    getline(cin, key);

    cout << "Choose an option:" << endl;
    cout << "1. Encrypt a message" << endl;
    cout << "2. Decrypt a message" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.ignore(); // Clear input buffer

    if (choice == 1) {
        cout << "Enter plaintext to encrypt: ";
        getline(cin, inputText);
        result = encryptText(inputText, key);

        cout << "Encrypted text (ASCII values):" << endl;
        for (char c : result) {
            // Display ASCII values to make output readable
            cout << static_cast<int>(c) << " ";
        }
        cout << endl;
    }
    else if (choice == 2) {
        cout << "Enter ASCII values of the ciphertext (separated by spaces): ";
        string asciiInput;
        getline(cin, asciiInput);
        result = "";

        size_t pos = 0;
        while ((pos = asciiInput.find(" ")) != string::npos) {
            int asciiValue = stoi(asciiInput.substr(0, pos));
            result += static_cast<char>(asciiValue);
            asciiInput.erase(0, pos + 1);
        }
        if (!asciiInput.empty()) {
            result += static_cast<char>(stoi(asciiInput));
        }

        string decrypted = decryptText(result, key);
        cout << "Decrypted text: " << decrypted << endl;
    }
    else {
        cout << "Invalid choice. Exiting..." << endl;
    }

    return 0;
}
