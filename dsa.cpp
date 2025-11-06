dsa email inbox management system mini project

#include <iostream>
#include <string>
#include <unordered_map>
#include <list> // Using std::list for Doubly Linked List for simplicity
#include <iomanip>

using namespace std;

// --- 1. Email Structure ---
struct Email {
    int id;
    string sender;
    string subject;
    string body;
    bool isRead;
    // For sorting: a simple timestamp or sequential ID is used here
};

// --- 2. Inbox Management Class (Using DSA) ---
class InboxManager {
private:
    // Doubly Linked List: Stores emails in chronological order (by ID)
    // std::list is a highly optimized Doubly Linked List implementation
    list<Email> inboxList;

    // Hash Table (Unordered Map): Maps Email ID to the iterator/pointer 
    // in the list for O(1) direct access.
    unordered_map<int, list<Email>::iterator> emailIndex;
    int next_email_id;

public:
    InboxManager() : next_email_id(1001) {}
    
    // Helper function to create a new Email object
    Email createEmail(const string& s, const string& sub, const string& b) {
        Email newMail;
        newMail.id = next_email_id++;
        newMail.sender = s;
        newMail.subject = sub;
        newMail.body = b;
        newMail.isRead = false;
        return newMail;
    }

    // --- DSA Operation: Insert (O(1) average time) ---
    void addEmail(const string& sender, const string& subject, const string& body) {
        Email newMail = createEmail(sender, subject, body);
        
        // 1. Insert into the Doubly Linked List (at the back for chronological order)
        inboxList.push_back(newMail); 
        
        // 2. Store the iterator (position) in the Hash Map for O(1) lookup
        emailIndex[newMail.id] = prev(inboxList.end()); 

        cout << "✅ New email added! ID: " << newMail.id << " from: " << newMail.sender << endl;
    }

    // --- DSA Operation: Search (O(1) average time) ---
    void viewEmail(int id) {
        // 1. Check Hash Map for existence (O(1) average)
        auto it = emailIndex.find(id); 
        
        if (it != emailIndex.end()) {
            // Get the iterator from the map
            list<Email>::iterator mailIt = it->second;
            
            // Mark as read
            mailIt->isRead = true;

            // Display the full email
            cout << "\n--- Viewing Email ID: " << mailIt->id << " ---" << endl;
            cout << "From: " << mailIt->sender << endl;
            cout << "Subject: " << mailIt->subject << endl;
            cout << "Status: " << (mailIt->isRead ? "READ" : "UNREAD") << endl;
            cout << "---------------------------------------" << endl;
            cout << mailIt->body << endl;
            cout << "---------------------------------------" << endl;
        } else {
            cout << "❌ Error: Email with ID " << id << " not found." << endl;
        }
    }

    // --- DSA Operation: Traversal (O(N) time) ---
    void displayInboxSummary() {
        if (inboxList.empty()) {
            cout << "Inbox is empty." << endl;
            return;
        }

        cout << "\n--- Inbox Summary ---" << endl;
        cout << left << setw(8) << "ID" 
             << setw(10) << "STATUS" 
             << setw(20) << "SENDER" 
             << "SUBJECT" << endl;
        cout << "---------------------------------------------------------" << endl;

        // Iterate through the Doubly Linked List
        for (const auto& mail : inboxList) {
            cout << left << setw(8) << mail.id
                 << setw(10) << (mail.isRead ? "READ" : "UNREAD")
                 << setw(20) << mail.sender
                 << mail.subject << endl;
        }
        cout << "---------------------------------------------------------" << endl;
    }
    
    // --- Additional DSA Feature: Deletion (O(1) average time) ---
    void deleteEmail(int id) {
        auto mapIt = emailIndex.find(id);
        
        if (mapIt != emailIndex.end()) {
            // 1. Get the iterator from the map
            list<Email>::iterator listIt = mapIt->second;
            
            // 2. Erase from the Doubly Linked List (O(1) for std::list)
            inboxList.erase(listIt);
            
            // 3. Erase the entry from the Hash Map (O(1) average)
            emailIndex.erase(mapIt);
            
            cout << "🗑️ Email ID " << id << " successfully deleted." << endl;
        } else {
            cout << "❌ Error: Email with ID " << id << " not found for deletion." << endl;
        }
    }
};

// --- 3. Main Function / Demonstration ---
int main() {
    InboxManager myInbox;
    
    // Add emails
    myInbox.addEmail("Alice@corp.com", "Project Status Update", "The quarterly report is attached...");
    myInbox.addEmail("Bob@freelance.net", "Invoice for Q3", "Please find the attached invoice for services...");
    myInbox.addEmail("System@alert.com", "Security Alert", "Your password was recently changed.");
    
    // Display the initial inbox summary
    myInbox.displayInboxSummary();
    
    // View an email by ID (O(1) lookup using the Hash Map)
    cout << "\n--- Viewing Email 1002 ---" << endl;
    myInbox.viewEmail(1002);
    
    // Display summary again to see the status change
    myInbox.displayInboxSummary();
    
    // Delete an email (O(1) deletion)
    myInbox.deleteEmail(1001);
    
    // Final summary
    myInbox.displayInboxSummary();

    return 0;
}
