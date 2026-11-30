#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>
using namespace std;


class phuong_tien {
private:
    int ma_xe;
    string loai_xe;
    int gio_vao;
    int tg_do;

public:
    phuong_tien();
    phuong_tien(int ma, string loai, int gio, int tg);

    int lay_ma_xe() const;
    string lay_loai_xe() const;
    double tinh_phi() const;
    void hien_thi() const;
};

phuong_tien::phuong_tien() : ma_xe(0), loai_xe(""), gio_vao(0), tg_do(0) {}

phuong_tien::phuong_tien(int ma, string loai, int gio, int tg)
    : ma_xe(ma), loai_xe(loai), gio_vao(gio), tg_do(tg) {}

int phuong_tien::lay_ma_xe() const { return ma_xe; }
string phuong_tien::lay_loai_xe() const { return loai_xe; }

double phuong_tien::tinh_phi() const {
    double gia = (loai_xe == "Car") ? 6.0 : (loai_xe == "Motorcycle") ? 4.0 : 2.0;
    bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
    double tong = 0;
    for (int h = 0; h < tg_do; ++h) {
        if (h < 2) tong += gia * (cao_diem ? 1.30 : 0.95);
        else       tong += gia * 0.90;
    }
    return tong;
}

void phuong_tien::hien_thi() const {
    cout << "  ID: " << ma_xe << " | " << loai_xe
         << " | " << gio_vao << "h | " << tg_do << "h"
         << " | Phi: $" << fixed << setprecision(2) << tinh_phi() << "\n";
}


class bai_xe {
private:
    int ma_bai;
    char kich_thuoc;
    phuong_tien ds_xe[3];
    int so_xe;

    int lay_suc_chua() const;

public:
    bai_xe();
    bai_xe(int ma, char kt);

    int lay_ma() const;
    bool them(phuong_tien v);
    bool xoa(int ma_xe);
    bool chua(int ma_xe) const;
    void hien_thi() const;
    int hien_thi_theo_loai(string loai) const;
    bool co_loai(string loai, int& dem, double& tong) const;
};

bai_xe::bai_xe() : ma_bai(0), kich_thuoc('S'), so_xe(0) {}

bai_xe::bai_xe(int ma, char kt) : ma_bai(ma), kich_thuoc(kt), so_xe(0) {}

int bai_xe::lay_ma() const { return ma_bai; }

int bai_xe::lay_suc_chua() const {
    return (kich_thuoc == 'S') ? 1 : (kich_thuoc == 'M') ? 2 : 3;
}

bool bai_xe::them(phuong_tien v) {
    if (so_xe >= lay_suc_chua()) return false;
    ds_xe[so_xe] = v;
    so_xe++;
    return true;
}

bool bai_xe::xoa(int ma_xe) {
    for (int i = 0; i < so_xe; ++i) {
        if (ds_xe[i].lay_ma_xe() == ma_xe) {
            for (int j = i; j < so_xe - 1; ++j) {
                ds_xe[j] = ds_xe[j + 1];
            }
            so_xe--;
            return true;
        }
    }
    return false;
}

bool bai_xe::chua(int ma_xe) const {
    for (int i = 0; i < so_xe; ++i) {
        if (ds_xe[i].lay_ma_xe() == ma_xe) return true;
    }
    return false;
}

void bai_xe::hien_thi() const {
    int cap = lay_suc_chua();
    cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
         << so_xe << "/" << cap << " xe\n";
    for (int i = 0; i < so_xe; ++i) {
        ds_xe[i].hien_thi();
    }
}

int bai_xe::hien_thi_theo_loai(string loai) const {
    int dem = 0;
    for (int i = 0; i < so_xe; ++i) {
        if (ds_xe[i].lay_loai_xe() == loai) {
            cout << "[Bai " << ma_bai << "]";
            ds_xe[i].hien_thi();
            ++dem;
        }
    }
    return dem;
}

bool bai_xe::co_loai(string loai, int& dem, double& tong) const {
    dem = 0; tong = 0;
    for (int i = 0; i < so_xe; ++i) {
        if (ds_xe[i].lay_loai_xe() == loai) {
            ++dem;
            tong += ds_xe[i].tinh_phi();
        }
    }
    return dem > 0;
}

class SystemInterface {
private:
    bai_xe ds_bai[3];
    int so_bai;

    int nhap_so(const string& tb);
    int nhap_so_hop_le(const string& tb, int min_v, int max_v);
    char nhap_kich_thuoc();
    string nhap_loai_xe();
    bool trung_ma_bai(int ma) const;
    bool trung_ma_xe(int ma) const;

public:
    SystemInterface();
    void runMenu();
};

SystemInterface::SystemInterface() : so_bai(0) {}

int SystemInterface::nhap_so(const string& tb) {
    int x;
    while (true) {
        cout << tb;
        cin >> x;
        if (!cin.fail()) {
            cin.ignore(1000, '\n');
            return x;
        }
        cout << "Loi: Vui long nhap so nguyen!\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

int SystemInterface::nhap_so_hop_le(const string& tb, int min_v, int max_v) {
    while (true) {
        int x = nhap_so(tb);
        if (x >= min_v && x <= max_v) return x;
        cout << "Loi: Gia tri phai tu " << min_v << " den " << max_v << "!\n";
    }
}

char SystemInterface::nhap_kich_thuoc() {
    char kt;
    while (true) {
        cout << "Kich thuoc (S/M/L): ";
        cin >> kt;
        cin.ignore(1000, '\n');
        kt = toupper(kt);
        if (kt == 'S' || kt == 'M' || kt == 'L') return kt;
        cout << "Loi: Chi chap nhan S, M hoac L!\n";
    }
}

string SystemInterface::nhap_loai_xe() {
    string loai;
    while (true) {
        cout << "Loai (Car/Motorcycle/Bicycle): ";
        cin >> loai;
        cin.ignore(1000, '\n');
        if (loai == "Car" || loai == "Motorcycle" || loai == "Bicycle") return loai;
        cout << "Loi: Chi chap nhan Car, Motorcycle hoac Bicycle!\n";
    }
}

bool SystemInterface::trung_ma_bai(int ma) const {
    for (int i = 0; i < so_bai; ++i) {
        if (ds_bai[i].lay_ma() == ma) return true;
    }
    return false;
}

bool SystemInterface::trung_ma_xe(int ma) const {
    for (int i = 0; i < so_bai; ++i) {
        if (ds_bai[i].chua(ma)) return true;
    }
    return false;
}

void SystemInterface::runMenu() {
    int chon;
    while (true) {
        cout << "\n===== QUAN LY BAI DO XE =====\n";
        cout << "1. Tao bai do\n";
        cout << "2. Them xe\n";
        cout << "3. Xoa bai do\n";
        cout << "4. Lay xe ra\n";
        cout << "5. Hien thi tat ca bai do\n";
        cout << "6. Hien thi xe theo bai\n";
        cout << "7. Liet ke xe theo loai\n";
        cout << "8. Bao cao phi trung binh\n";
        cout << "9. Thoat\n";
        chon = nhap_so("Chon: ");

        switch (chon) {
            case 1: {
                if (so_bai >= 3) {
                    cout << "He thong da dat toi da 3 bai do!\n";
                    break;
                }
                int ma = nhap_so("Ma bai: ");
                if (trung_ma_bai(ma)) {
                    cout << "Loi: Ma bai " << ma << " da ton tai!\n";
                    break;
                }
                char kt = nhap_kich_thuoc();
                ds_bai[so_bai] = bai_xe(ma, kt);
                so_bai++;
                cout << "Da tao bai " << ma << "\n";
                break;
            }
            case 2: {
                if (so_bai == 0) {
                    cout << "Chua co bai do nao! Vui long tao bai truoc.\n";
                    break;
                }
                int ma = nhap_so("Ma xe: ");
                if (trung_ma_xe(ma)) {
                    cout << "Loi: Ma xe " << ma << " da ton tai!\n";
                    break;
                }
                string loai = nhap_loai_xe();
                int gio = nhap_so_hop_le("Gio vao (0-23): ", 0, 23);
                int tg = nhap_so_hop_le("Thoi luong (1-23): ", 1, 23);

                phuong_tien v(ma, loai, gio, tg);
                bool ok = false;
                for (int i = 0; i < so_bai; ++i) {
                    if (!ok) ok = ds_bai[i].them(v);
                }

                if (ok) cout << "Da them xe " << ma << " | Phi: $" << fixed << setprecision(2) << v.tinh_phi() << "\n";
                else    cout << "Tat ca bai da day!\n";
                break;
            }
            case 3: {
                int ma = nhap_so("Ma bai can xoa: ");
                bool tim_thay = false;
                for (int i = 0; i < so_bai; ++i) {
                    if (ds_bai[i].lay_ma() == ma) {
                        for (int j = i; j < so_bai - 1; ++j) {
                            ds_bai[j] = ds_bai[j + 1];
                        }
                        so_bai--;
                        tim_thay = true;
                        cout << "Da xoa bai " << ma << "\n";
                        break;
                    }
                }
                if (!tim_thay) {
                    cout << "Khong tim thay bai " << ma << "\n";
                }
                break;
            }
            case 4: {
                int ma = nhap_so("Ma xe can lay ra: ");
                bool ok = false;
                for (int i = 0; i < so_bai; ++i) {
                    if (!ok) ok = ds_bai[i].xoa(ma);
                }
                cout << (ok ? "Da lay xe ra\n" : "Khong tim thay xe\n");
                break;
            }
            case 5: {
                if (so_bai == 0) {
                    cout << "Chua co bai do nao trong he thong.\n";
                    break;
                }
                for (int i = 0; i < so_bai; ++i) {
                    ds_bai[i].hien_thi();
                }
                break;
            }
            case 6: {
                int ma = nhap_so("Ma bai: ");
                bool tim_thay = false;
                for (int i = 0; i < so_bai; ++i) {
                    if (ds_bai[i].lay_ma() == ma) {
                        ds_bai[i].hien_thi();
                        tim_thay = true;
                        break;
                    }
                }
                if (!tim_thay) cout << "Khong tim thay bai " << ma << "\n";
                break;
            }
            case 7: {
                string loai = nhap_loai_xe();
                int tong_tim = 0;
                for (int i = 0; i < so_bai; ++i) {
                    tong_tim += ds_bai[i].hien_thi_theo_loai(loai);
                }
                if (tong_tim == 0) cout << "Khong co xe loai " << loai << " nao.\n";
                break;
            }
            case 8: {
                string loai_arr[3] = {"Car", "Motorcycle", "Bicycle"};
                for (int t = 0; t < 3; ++t) {
                    int dem = 0; double tong = 0;
                    int d; double s;
                    for (int i = 0; i < so_bai; ++i) {
                        ds_bai[i].co_loai(loai_arr[t], d, s);
                        dem += d;
                        tong += s;
                    }
                    cout << loai_arr[t] << ": ";
                    if (dem == 0) cout << "khong co xe\n";
                    else cout << dem << " xe | TB: $" << fixed << setprecision(2) << tong / dem << "\n";
                }
                break;
            }
            case 9:
                return;
            default:
                cout << "Lua chon khong hop le! Vui long chon tu 1 den 9.\n";
                break;
        }
    }
}

int main() {
    SystemInterface sys;
    sys.runMenu();
    return 0;
}
