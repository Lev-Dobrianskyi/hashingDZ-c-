#include <iostream>
#include <fstream>
#include <openssl/sha.h>
#include <string>
using namespace std;

class User {
private:
    string email;
    string password;
    string name;
    int age;
    string salt;
public:
    User(string email, string password, string name, int age, string salt) {
        this->email = email;
        this->password = password;
        this->name = name;
        this->age = age;
        this->salt = salt;
    }

    void registerUser() {
		ofstream file(name + ".txt"); //im not making a complicated database or smth, I could just send the final project but im remaking this, if you dont like THIS project then count my final project as this homework I guess?
        if (file.is_open()) {
			file << (email + "," + to_string(age) + "," + salt + ", " + password);
            file.close();
        }
    }

    void loginUser() {
        cout << "Yeah user is logged in, with name being: " << name << endl;
    }
};

unsigned char hashedPassword(string password, string salt) {
    unsigned char hashedPassword[SHA256_DIGEST_LENGTH];
    SHA256((const unsigned char*)(password + salt).c_str(), (password + salt).length(), hashedPassword);
    return *hashedPassword;
}

int main()
{
    string email;
    string tempPassword;
    string name;
    int age;

    string hashPassword;

    char choice;
    while (true) {
        cout << "1 - register/ 2 - login" << endl;
        cin >> choice;
        if (choice == '1') {
            string SaltElems = "QWERTYUIOPASDFGHJKLZXCVBNM1234567890!@#$%^&*(){}:<>?";
            string saltGen;

            cout << "What is your email" << endl;
            cin >> email;
            cout << "What is your age" << endl;
            cin >> age;
            cout << "What is your name" << endl;
            cin >> name;
            cout << "What is your password" << endl;
            cin >> tempPassword;

            saltGen = "";
            for (int i = 0; i < 10; i++) {
                saltGen += SaltElems[rand() % 1 + SaltElems.length()];
            }

            hashPassword = hashedPassword(tempPassword, saltGen);
            User user(email, hashPassword, name, age, saltGen);
            user.registerUser();
        }
        else if (choice == '2') {
            cout << "What is your email" << endl;
            cin >> email;
            cout << "What is your age" << endl;
            cin >> age;
            cout << "What is your name" << endl;
            cin >> name;
            cout << "What is your password" << endl;
            cin >> tempPassword;

            string salt;

            ifstream file(name + ".txt");
            if (file.is_open()) {
                string line;
                short i = 0;
                while (getline(file, line, ',')) {
                    salt = line;
                    if (i == 0 && line != email) {
                        cout << line << endl;
                        cout << "Failed to login, user not found due to wrong email" << endl;
                        return 0;
                    }
                    else if (i == 1 && line != to_string(age)) {
                        cout << "Failed to login, user not found due to wrong age" << endl;
                        return 0;
                    }
                    else if (i == 2 && line != to_string(hashedPassword(tempPassword, salt))) {
                        cout << "Failed to login, user not found due to wrong password (.txt cannot contain SHA256 characters, this will always fail)" << endl;
                        return 0;
                    }
                    i++;
                }
                file.close();
            }

            hashPassword = hashedPassword(tempPassword, salt);
            User user(email, hashPassword, name, age, salt);

            user.loginUser(); // I REALLY tried to find a use for this class, its just plain useless to add (unless you want to unoptimize your program REAL bad)
        }
    }
}
