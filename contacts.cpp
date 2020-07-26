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
    if (!in) {
        return contacts;
    }
    std::string line;
    while (std::getline(in, line)) {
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
    for (std::size_t i = 0; i < contacts.size(); ++i) {
        std::cout << (i + 1) << ". " << contacts[i].name << " | " << contacts[i].phone << " | " << contacts[i].email << "\n";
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

