#include <iostream>
#include <string>
#include <vector>
using namespace std;
// Lop Work dai dien cho 1 cong viec
class Work {
private:
    int id;                 // ma cong viec (tu tang)
    string content;         // noi dung cong viec
    int timeNeed;           // thoi gian can thuc hien (so gio)
    string dateCreate;      // ngay tao (dd/MM/yyyy)
    string status;          // trang thai: Dang lam / Hoan thanh / Ko hoan thanh
public:
    // Ham tao
    Work(int id, string content, int timeNeed, string dateCreate) {
        this->id = id;
        this->content = content;
        this->timeNeed = timeNeed;
        this->dateCreate = dateCreate;
        this->status = "Dang lam"; // mac dinh khi tao
    }
    // Getter
    int getId() { return id; }
    string getContent() { return content; }
    int getTimeNeed() { return timeNeed; }
    string getDateCreate() { return dateCreate; }
    string getStatus() { return status; }
    // Setter
    void setContent(string newContent) { content = newContent; }
    void setStatus(string newStatus) { status = newStatus; }
    // Ham hien thi thong tin cong viec
    void display() {
        cout << "Ma CV: " << id << endl;
        cout << "Noi dung: " << content << endl;
        cout << "Thoi gian can: " << timeNeed << " gio" << endl;
        cout << "Ngay tao: " << dateCreate << endl;
        cout << "Trang thai: " << status << endl;
        cout << "-----------------------------" << endl;
    }
};
// Lop WorkManager quan ly danh sach cong viec
class WorkManager {
private:
    vector<Work> works;   // danh sach cong viec
    int nextId;           // bien dem tu tang ma cong viec

public:
    WorkManager() {
        nextId = 1;
    }

    // Them cong viec moi
    void addWork(string content, int timeNeed, string dateCreate) {
        Work w(nextId, content, timeNeed, dateCreate);
        works.push_back(w);
        nextId++;
        cout << "Them cong viec thanh cong!\n";
    }
    // Hien thi danh sach cong viec
    void displayAll() {
        if (works.size() == 0) {
            cout << "Danh sach rong!\n";
            return;
        }
        for (int i = 0; i < works.size(); i++) {
            works[i].display();
        }
    }
    // Cap nhat noi dung cong viec theo id
    void updateContent(int id, string newContent) {
        for (int i = 0; i < works.size(); i++) {
            if (works[i].getId() == id) {
                works[i].setContent(newContent);
                cout << "Cap nhat noi dung thanh cong!\n";
                return;
            }
        }
        cout << "Khong tim thay cong viec co ma " << id << endl;
    }
    // Thay doi trang thai cong viec
    void changeStatus(int id, string newStatus) {
        for (int i = 0; i < works.size(); i++) {
            if (works[i].getId() == id) {
                if (works[i].getStatus() == "Dang lam") {
                    works[i].setStatus(newStatus);
                    cout << "Thay doi trang thai thanh cong!\n";
                } else {
                    cout << "Chi duoc thay doi trang thai khi cong viec dang lam!\n";
                }
                return;
            }
        }
        cout << "Khong tim thay cong viec co ma " << id << endl;
    }
    // Loc cong viec theo trang thai
    void filterByStatus(string status) {
        bool found = false;
        for (int i = 0; i < works.size(); i++) {
            if (works[i].getStatus() == status) {
                works[i].display();
                found = true;
            }
        }
        if (!found) {
            cout << "Khong co cong viec nao co trang thai: " << status << endl;
        }
    }
};
// Ham kiem tra chuoi co toan so hay khong
bool isAllDigits(string s) {
    for (int i = 0; i < s.length(); i++) {
        if (!isdigit(s[i])) return false;
    }
    return true;
}
// Ham main hien thi menu
int main() {
    WorkManager manager;
    int choice;
    do {
        cout << "-------------------MENU----------------------\n";
        cout << "1. Hien thi danh sach\n";
        cout << "2. Them cong viec\n";
        cout << "3. Cap nhat noi dung CV\n";
        cout << "4. Chuyen trang thai\n";
        cout << "5. Loc cong viec theo trang thai\n";
        cout << "6. Thoat\n";
        cout << "--------------------------------------------\n";
        cout << "Nhap lua chon: ";
        cin >> choice;
        cin.ignore();
        if (choice == 1) {
            manager.displayAll();
        } else if (choice == 2) {
            string content, date;
            int timeNeed;
            cout << "Nhap noi dung cong viec: ";
            getline(cin, content);
            if (isAllDigits(content)) {
                cout << "Loi: Noi dung cong viec khong duoc nhap so!\n";
                continue;
            }
            cout << "Nhap thoi gian can (gio): ";
            cin >> timeNeed;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Loi: Ban phai nhap so nguyen cho thoi gian!\n";
                continue;
            }
            if (timeNeed <= 0) {
                cout << "Loi: Thoi gian phai lon hon 0!\n";
                continue;
            }
            cin.ignore();
            cout << "Nhap ngay tao (dd/MM/yyyy): ";
            getline(cin, date);
            if (date.length() != 10 || date[2] != '/' || date[5] != '/') {
                cout << "Loi: Ngay thang nam khong dung dinh dang!\n";
                continue;
            }
            manager.addWork(content, timeNeed, date);
        } else if (choice == 3) {
            int id;
            string newContent;
            cout << "Nhap ma cong viec can cap nhat: ";
            cin >> id;
            cin.ignore();
            cout << "Nhap noi dung moi: ";
            getline(cin, newContent);
            manager.updateContent(id, newContent);
        } else if (choice == 4) {
            int id;
            string newStatus;
            cout << "Nhap ma cong viec can doi trang thai: ";
            cin >> id;
            cin.ignore();
            cout << "Nhap trang thai moi (Hoan thanh/Ko hoan thanh): ";
            getline(cin, newStatus);
            if (newStatus != "Hoan thanh" && newStatus != "Ko hoan thanh") {
                cout << "Loi: Trang thai khong hop le!\n";
                continue;
            }
            manager.changeStatus(id, newStatus);
        } else if (choice == 5) {
            string status;
            cout << "Nhap trang thai muon loc (Dang lam/Hoan thanh/Ko hoan thanh): ";
            getline(cin, status);
            manager.filterByStatus(status);
        } else if (choice == 6) {
            cout << "Thoat chuong trinh!\n";
        } else {
            cout << "Lua chon khong hop le!\n";
        }
    } while (choice != 6);
}
