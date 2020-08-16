#include "contacts.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>

static std::string toLowerCopy(const std::string& text) {
    std::string out = text;
    for (char& ch : out) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return out;
}

static std::string sanitizeField(const std::string& raw) {
    std::string clean;
    clean.reserve(raw.size());
    for (char ch : raw) {
        if (ch != '|' && ch != '\n' && ch != '\r') {
            clean.push_back(ch);
        }
    }
    return clean;
}

std::vector<Contact> loadContacts(const std::string& path) {
    std::vector<Contact> contacts;
    std::ifstream in(path);
    if (!in.is_open()) {
        return contacts;
    }
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) continue;
        std::istringstream iss(line);
        std::string name, phone, email;
        if (std::getline(iss, name, '|') && std::getline(iss, phone, '|') && std::getline(iss, email)) {
            if (!name.empty() && !phone.empty() && !email.empty()) {
                contacts.push_back({name, phone, email});
            }
        }
    }
    return contacts;
}

bool saveContacts(const std::string& path, const std::vector<Contact>& contacts) {
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }
    for (const auto& c : contacts) {
        out << sanitizeField(c.name) << "|" << sanitizeField(c.phone) << "|" << sanitizeField(c.email) << "\n";
    }
    return out.good();
}

bool isValidPhone(const std::string& phone) {
    int digits = 0;
    for (char ch : phone) {
        if (std::isdigit(static_cast<unsigned char>(ch))) {
            digits++;
        } else if (ch != '-' && ch != ' ' && ch != '+') {
            return false;
        }
    }
    return digits >= 6 && digits <= 15;
}

bool addContact(std::vector<Contact>& contacts, const Contact& entry) {
    if (entry.name.empty() || entry.phone.empty()) return false;
    if (!isValidPhone(entry.phone)) return false;
    contacts.push_back(entry);
    return true;
}

void listContacts(const std::vector<Contact>& contacts) {
    if (contacts.empty()) {
        std::cout << "No contacts saved.\n";
        return;
    }
    std::vector<Contact> sorted = contacts;
    std::sort(sorted.begin(), sorted.end(), [](const Contact& a, const Contact& b) {
        return toLowerCopy(a.name) < toLowerCopy(b.name);
    });
    for (std::size_t i = 0; i < sorted.size(); ++i) {
        std::cout << (i + 1) << ". " << sorted[i].name << " | " << sorted[i].phone << " | " << sorted[i].email << "\n";
    }
}

std::vector<Contact> searchContacts(const std::vector<Contact>& contacts, const std::string& query) {
    std::vector<Contact> matches;
    std::string needle = toLowerCopy(query);
    for (const auto& c : contacts) {
        if (toLowerCopy(c.name).find(needle) != std::string::npos) {
            matches.push_back(c);
        }
    }
    return matches;
}

bool deleteContactByName(std::vector<Contact>& contacts, const std::string& name) {
    std::string target = toLowerCopy(name);
    auto it = std::remove_if(contacts.begin(), contacts.end(), [&](const Contact& c) {
        return toLowerCopy(c.name) == target;
    });
    if (it == contacts.end()) return false;
    contacts.erase(it, contacts.end());
    return true;
}

bool editContact(std::vector<Contact>& contacts, const std::string& name,
                 const std::string& newPhone, const std::string& newEmail) {
    if (!isValidPhone(newPhone) || newEmail.empty()) return false;
    std::string target = toLowerCopy(name);
    for (auto& c : contacts) {
        if (toLowerCopy(c.name) == target) {
            c.phone = newPhone;
            c.email = newEmail;
            return true;
        }
    }
    return false;
}

void runContactsMenu(const std::string& path) {
    std::vector<Contact> contacts = loadContacts(path);
    int choice = -1;
    while (true) {
        std::cout << "\n--- Contacts (" << contacts.size() << ") ---\n";
        std::cout << "1. List All\n2. Search\n3. Add Contact\n4. Delete Contact\n5. Edit Contact\n0. Save & Back\nChoice: ";
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (choice == 0) {
            saveContacts(path, contacts);
            break;
        }
        if (choice == 1) {
            listContacts(contacts);
        } else if (choice == 2) {
            std::string q;
            std::cout << "Search name: ";
            std::getline(std::cin, q);
            listContacts(searchContacts(contacts, q));
        } else if (choice == 3) {
            Contact c;
            std::cout << "Name: "; std::getline(std::cin, c.name);
            std::cout << "Phone: "; std::getline(std::cin, c.phone);
            std::cout << "Email: "; std::getline(std::cin, c.email);
            if (addContact(contacts, c)) {
                saveContacts(path, contacts);
                std::cout << "Contact added.\n";
            } else {
                std::cout << "Invalid contact fields.\n";
            }
        } else if (choice == 4) {
            std::string name;
            std::cout << "Exact name to delete: ";
            std::getline(std::cin, name);
            if (deleteContactByName(contacts, name)) {
                saveContacts(path, contacts);
                std::cout << "Contact deleted.\n";
            } else {
                std::cout << "Contact not found.\n";
            }
        } else if (choice == 5) {
            std::string name, phone, email;
            std::cout << "Existing name: "; std::getline(std::cin, name);
            std::cout << "New phone: "; std::getline(std::cin, phone);
            std::cout << "New email: "; std::getline(std::cin, email);
            if (editContact(contacts, name, phone, email)) {
                saveContacts(path, contacts);
                std::cout << "Contact updated.\n";
            } else {
                std::cout << "Contact not found or invalid details.\n";
            }
        }
    }
}
