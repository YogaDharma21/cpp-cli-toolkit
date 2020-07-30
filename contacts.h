#ifndef CONTACTS_H
#define CONTACTS_H

#include <string>
#include <vector>

struct Contact {
    std::string name;
    std::string phone;
    std::string email;
};

std::vector<Contact> loadContacts(const std::string& path);
bool saveContacts(const std::string& path, const std::vector<Contact>& contacts);
bool addContact(std::vector<Contact>& contacts, const Contact& entry);
void listContacts(const std::vector<Contact>& contacts);
std::vector<Contact> searchContacts(const std::vector<Contact>& contacts, const std::string& query);
bool deleteContactByName(std::vector<Contact>& contacts, const std::string& name);
bool isValidPhone(const std::string& phone);
bool editContact(std::vector<Contact>& contacts, const std::string& name, const std::string& newPhone, const std::string& newEmail);

void runContactsMenu(const std::string& path);

#endif
