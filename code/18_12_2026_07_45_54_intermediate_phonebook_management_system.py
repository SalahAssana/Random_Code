class Phonebook:
    def __init__(self):
        self.contacts = {}

    def add_contact(self, name, phone_number):
        if name not in self.contacts:
            self.contacts[name] = {"phone_number": phone_number}
            print(f"Contact {name} added successfully.")
        else:
            print("Contact already exists. Please try again.")

    def remove_contact(self, name):
        if name in self.contacts:
            del self.contacts[name]
            print(f"Contact {name} removed successfully.")
        else:
            print("Contact not found. Please try again.")

    def search_contact(self, name):
        if name in self.contacts:
            print(f"Phone number of {name}: {self.contacts[name]['phone_number']}")
        else:
            print("Contact not found. Please try again.")

    def display_contacts(self):
        for contact in self.contacts:
            print(f"{contact}: {self.contacts[contact]['phone_number']}")


def main():
    phonebook = Phonebook()

    while True:
        print("\nPhonebook Management System")
        print("1. Add Contact")
        print("2. Remove Contact")
        print("3. Search Contact")
        print("4. Display Contacts")
        print("5. Exit")

        choice = input("Choose an option: ")

        if choice == "1":
            name = input("Enter contact name: ")
            phone_number = input("Enter phone number: ")
            phonebook.add_contact(name, phone_number)
        elif choice == "2":
            name = input("Enter contact name to remove: ")
            phonebook.remove_contact(name)
        elif choice == "3":
            name = input("Enter contact name to search: ")
            phonebook.search_contact(name)
        elif choice == "4":
            phonebook.display_contacts()
        elif choice == "5":
            print("Exiting...")
            break
        else:
            print("Invalid option. Please try again.")


if __name__ == '__main__':
    main()