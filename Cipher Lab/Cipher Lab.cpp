#include<iostream>
#include<vector>
#include<string>
#include<queue>
using namespace std;

queue<string> history;

class Caesar
{
private:
	int secret_key = 0;
	vector<char> Secret_message;
	vector<char> Encrypted_message;

public:

	void Encryption() {

		Secret_message.clear();
		Encrypted_message.clear();

		string word;
		string key_input;

		cout << "Hello from Caesar Cipher ( Encryption your Message) ." << endl;
		cout << "Enter the Secret Key (integer number): ";
		cin >> key_input;

		bool valid = true;
		for (int i = 0; i < key_input.size(); i++) {
			if (!isdigit(key_input[i])) {
				valid = false;
				break;
			}
		}

		if (!valid) {
			cout << "Invalid key! Please enter numbers only.\n";
			return;
		}

		secret_key = stoi(key_input);
		secret_key = abs(secret_key);

		cout << "Enter the Secret Message: ";
		cin.ignore();
		getline(cin, word);

		string encrypted_s = "";
		for (int i = 0; i < word.size(); i++) {
			char ch = word[i];
			if (ch >= 'A' && ch <= 'Z') {
				char encrypted = ((ch - 'A') + secret_key) % 26 + 'A';
				Encrypted_message.push_back(encrypted);
				encrypted_s += encrypted;
			}
			else if (ch >= 'a' && ch <= 'z') {
				char encrypted = ((ch - 'a') + secret_key) % 26 + 'a';
				Encrypted_message.push_back(encrypted);
				encrypted_s += encrypted;
			}
			else {
				Encrypted_message.push_back(ch);
				encrypted_s += ch;
			}
		}

		cout << "Encrypted Message is: ";
		printVector(Encrypted_message);

		history.push("[Caesar Encryption ]" + word + " --> " + encrypted_s);
	}

	void Decryption() {

		Encrypted_message.clear();
		Secret_message.clear();

		string key_input;
		cout << "Hello from Caesar Cipher (Decryption your Message )." << endl;
		cout << "Enter the Secret Key (integer number): ";
		cin >> key_input;

		bool valid = true;
		for (int i = 0; i < key_input.size(); i++) {
			if (!isdigit(key_input[i])) {
				valid = false;
				break;
			}
		}

		if (!valid) {
			cout << "Invalid key! Please enter numbers only.\n";
			return;
		}

		secret_key = stoi(key_input);
		secret_key = abs(secret_key);

		string word;
		cout << "Enter the Encrypted Message: ";
		cin.ignore();
		getline(cin, word);
		string decrypted_s = "";

		for (int i = 0; i < word.size(); i++) {
			char ch = word[i];
			if (ch >= 'A' && ch <= 'Z') {
				char decrypted = ((ch - 'A' - secret_key + 26) % 26) + 'A';
				Secret_message.push_back(decrypted);
				decrypted_s += decrypted;
			}
			else if (ch >= 'a' && ch <= 'z') {
				char decrypted = ((ch - 'a' - secret_key + 26) % 26) + 'a';
				Secret_message.push_back(decrypted);
				decrypted_s += decrypted;
			}
			else {
				Secret_message.push_back(ch);
				decrypted_s += ch;
			}
		}

		cout << "Secret Message is: ";
		printVector(Secret_message);

		history.push("[Caesar Decryption ]" + word + " --> " + decrypted_s);
	}

	void printVector(vector<char> vec) {
		for (int i = 0; i < vec.size(); i++) {
			cout << vec[i];
		}
		cout << endl << "******************************" << endl;
	}

};

class Vigenere {
private:
	vector<char> vig_secret_message;
	vector<char> vig_Encrypted_message;
	string password, pass;

public:
	void vig_Encryption() {

		vig_secret_message.clear();
		vig_Encrypted_message.clear();

		pass.clear();
		password.clear();

		string word;
		cout << "Hello from Vigenere Cipher ( Encryption your Message) ." << endl;
		if (!readPassword()) {
			cout << "Failed to enter a valid password after 3 attempts. Exiting encryption.\n";
			return;
		}

		cout << "Enter the Secret Message: ";
		getline(cin, word);

		for (int i = 0; i < word.size(); i++) {
			vig_secret_message.push_back(word[i]);
		}
		string encrypted_s = "";
		for (int i = 0; i < vig_secret_message.size(); i++) {
			char key_char = pass[i % pass.size()];
			if (key_char >= 'a' && key_char <= 'z') {
				key_char -= 32;
			}
			int shift = key_char - 'A';

			char ch = vig_secret_message[i];
			if (isupper(ch)) {
				vig_Encrypted_message.push_back(((ch - 'A' + shift) % 26) + 'A');
				encrypted_s += char(((ch - 'A' + shift) % 26) + 'A');
			}
			else if (islower(ch)) {
				vig_Encrypted_message.push_back(((ch - 'a' + shift) % 26) + 'a');
				encrypted_s += char(((ch - 'a' + shift) % 26) + 'a');
			}
			else {
				vig_Encrypted_message.push_back(ch);
				encrypted_s += ch;
			}
		}

		cout << "Encrypted Message is: ";
		printVector(vig_Encrypted_message);

		history.push("[Vigenere Encryption ]" + word + " --> " + encrypted_s);
	}

	void vig_Decryption() {

		vig_secret_message.clear();
		vig_Encrypted_message.clear();

		pass.clear();
		password.clear();

		string word;
		cout << "Hello from Vigenere Cipher ( Decryption your Message) ." << endl;

		if (!readPassword()) {
			cout << "Failed to enter a valid password after 3 attempts. Exiting decryption.\n";
			return;
		}

		cout << "Enter the Encrypted Message: ";
		getline(cin, word);

		for (int i = 0; i < word.size(); i++) {
			vig_Encrypted_message.push_back(word[i]);
		}
		string decrypted_s = "";

		for (int i = 0; i < vig_Encrypted_message.size(); i++) {
			char key_char = pass[i % pass.size()];
			if (key_char >= 'a' && key_char <= 'z') {
				key_char -= 32;
			}
			int shift = key_char - 'A';

			char ch = vig_Encrypted_message[i];
			if (isupper(ch)) {
				vig_secret_message.push_back(((ch - 'A' - shift + 26) % 26) + 'A');
				decrypted_s += char(((ch - 'A' - shift + 26) % 26) + 'A');
			}
			else if (islower(ch)) {
				vig_secret_message.push_back(((ch - 'a' - shift + 26) % 26) + 'a');
				decrypted_s += char(((ch - 'a' - shift + 26) % 26) + 'a');
			}
			else {
				vig_secret_message.push_back(ch);
				decrypted_s += ch;
			}
		}

		cout << "Secret Message is: ";
		printVector(vig_secret_message);

		history.push("[Vigenere Decryption ]" + word + " --> " + decrypted_s);
	}

	void printVector(vector<char> vec) {
		for (int i = 0; i < vec.size(); i++) {
			cout << vec[i];
		}
		cout << endl << "******************************" << endl;
	}

	bool readPassword() {
		for (int i = 0; i < 3; i++) {
			cout << "Enter the Secret Password: ";
			getline(cin, pass);

			if (pass.empty()) {
				cout << "Password cannot be empty. Please try again (" << (2 - i) << " attempts left)." << endl;
			}
			else {
				bool onlyLetters = true;
				for (int j = 0; j < pass.size(); j++) {
					if (!isalpha(pass[j])) {
						onlyLetters = false;
						break;
					}
				}

				if (!onlyLetters) {
					cout << "Password must contain letters only. Try again (" << (2 - i) << " attempts left)." << endl;
				}
				else {
					return true;
				}
			}
		}
		return false;
	}
};

void show_History() {
	if (history.empty()) {
		cout << "History is empty.\n";
		return;
	}
	queue<string> temp = history;
	while (!temp.empty()) {
		cout << temp.front() << endl;
		cout << "-----------" << endl;
		temp.pop(); 
	}
}



int main() {

	Caesar caesar;
	Vigenere vigenere;

	int choice;
	do {
		cout << "\n";
		cout << "========================================\n";
		cout << "        Simple Cryptography Tool        \n";
		cout << "========================================\n";
		cout << "[1] Caesar Encryption\n";
		cout << "[2] Caesar Decryption\n";
		cout << "[3] Vigenere Encryption\n";
		cout << "[4] Vigenere Decryption\n";
		cout << "[5] Show History\n";
		cout << "[6] Exit\n";

		cout << "Enter your choice: ";
		cin >> choice;
		cin.ignore();

		switch (choice) {
		case 1:
			caesar.Encryption();
			break;
		case 2:
			caesar.Decryption();
			break;
		case 3:
			vigenere.vig_Encryption();
			break;
		case 4:
			vigenere.vig_Decryption();
			break;
		case 5:
			show_History();
			break;
		case 6:
			cout << "Exiting... Goodbye!\n";
			break;
		default:
			cout << "Invalid choice. Try again.\n";
		}
	} while (choice != 6);

	return 0;
}

