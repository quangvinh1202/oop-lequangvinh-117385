#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

// ==================== LOP 1: HANG HOA ====================
class hang_hoa {
private:
    string ten_hang;
    string dvt;
    int so_luong;
    double don_gia;

public:
    hang_hoa();
    hang_hoa(string ten, string dv, int sl, double gia);

    string lay_ten() const;
    double tinh_thanh_tien() const;
    void hien_thi(int stt) const;
};

hang_hoa::hang_hoa() : ten_hang(""), dvt(""), so_luong(0), don_gia(0) {}

hang_hoa::hang_hoa(string ten, string dv, int sl, double gia)
    : ten_hang(ten), dvt(dv), so_luong(sl), don_gia(gia) {}

string hang_hoa::lay_ten() const { return ten_hang; }

double hang_hoa::tinh_thanh_tien() const {
    return so_luong * don_gia;
}

void hang_hoa::hien_thi(int stt) const {
    cout << "  " << stt << ". " << ten_hang
         << " | DVT: " << dvt
         << " | SL: " << so_luong
         << " | Don gia: " << fixed << setprecision(0) << don_gia
         << " | Thanh tien: " << tinh_thanh_tien() << "\n";
}

// ==================== LOP 2: HOA DON BAN HANG ====================
class hoa_don {
private:
    string so_hd;
    string ngay_lap;
    string ten_khach;
    string dia_chi;
    string dien_thoai;
    string mst;
    double thue_gtgt;
    string thanh_toan;
    string ghi_chu;

    static const int MAX_HANG = 15;     // Suc chua toi da 15 dong theo mau hoa don
    hang_hoa ds_hang[MAX_HANG];         // Mang tinh luu danh sach hang hoa
    int so_hang;                        // Kich thuoc logic (so mat hang thuc te)

public:
    hoa_don();
    hoa_don(string shd, string ngay, string khach, string dc, string dt,
            string ma_st, double thue, string tt, string gc);

    string lay_so_hd() const;
    string lay_ten_khach() const;
    bool isFull() const;
    bool them_hang(const hang_hoa& h);
    bool xoa_hang(int stt);

    double cong_tien_hang() const;
    double tien_thue() const;
    double tong_thanh_toan() const;
    void hien_thi() const;
};

hoa_don::hoa_don()
    : so_hd(""), ngay_lap(""), ten_khach(""), dia_chi(""), dien_thoai(""),
      mst(""), thue_gtgt(0), thanh_toan("Tien mat"), ghi_chu(""), so_hang(0) {}

hoa_don::hoa_don(string shd, string ngay, string khach, string dc, string dt,
                 string ma_st, double thue, string tt, string gc)
    : so_hd(shd), ngay_lap(ngay), ten_khach(khach), dia_chi(dc), dien_thoai(dt),
      mst(ma_st), thue_gtgt(thue), thanh_toan(tt), ghi_chu(gc), so_hang(0) {}

string hoa_don::lay_so_hd() const { return so_hd; }
string hoa_don::lay_ten_khach() const { return ten_khach; }

bool hoa_don::isFull() const {
    return so_hang >= MAX_HANG;
}

bool hoa_don::them_hang(const hang_hoa& h) {
    if (isFull()) return false;
    ds_hang[so_hang] = h;
    so_hang++;
    return true;
}

bool hoa_don::xoa_hang(int stt) {
    int idx = stt - 1;
    if (idx < 0 || idx >= so_hang) return false;
    for (int i = idx; i < so_hang - 1; ++i) {
        ds_hang[i] = ds_hang[i + 1];
    }
    so_hang--;
    return true;
}

double hoa_don::cong_tien_hang() const {
    double tong = 0;
    for (int i = 0; i < so_hang; ++i) {
        tong += ds_hang[i].tinh_thanh_tien();
    }
    return tong;
}

double hoa_don::tien_thue() const {
    return cong_tien_hang() * (thue_gtgt / 100.0);
}

double hoa_don::tong_thanh_toan() const {
    return cong_tien_hang() + tien_thue();
}

void hoa_don::hien_thi() const {
    cout << "So HD: " << so_hd << " | Ngay: " << ngay_lap
         << " | Ban cho: " << ten_khach << " [" << so_hang << "/" << MAX_HANG << " dong]\n";
    cout << "  Dia chi: " << dia_chi << " | Dien thoai: " << dien_thoai;
    if (!mst.empty()) cout << " | MST: " << mst;
    cout << "\n";

    if (so_hang == 0) {
        cout << "  (Chua co mat hang nao)\n";
    } else {
        for (int i = 0; i < so_hang; ++i) {
            ds_hang[i].hien_thi(i + 1);
        }
    }

    cout << "  Cong tien hang: " << fixed << setprecision(0) << cong_tien_hang()
         << " | Thue GTGT (" << thue_gtgt << "%): " << tien_thue()
         << " | TONG THANH TOAN: " << tong_thanh_toan() << "\n";
    cout << "  Thanh toan: " << thanh_toan;
    if (!ghi_chu.empty()) cout << " | Ghi chu: " << ghi_chu;
    cout << "\n";
}

// ==================== LOP 3: SYSTEM INTERFACE ====================
class SystemInterface {
private:
    static const int MAX_HD = 10;
    hoa_don ds_hd[MAX_HD];
    int so_hd;

    int nhap_so(const string& tb);
    double nhap_so_thuc(const string& tb);
    string nhap_chuoi(const string& tb);
    int tim_hd(const string& shd) const;

public:
    SystemInterface();
    bool trung_so_hd(const string& shd) const;
    string sinh_so_hd();
    void runMenu();
};

SystemInterface::SystemInterface() : so_hd(0) {
    srand(time(0));

    // Nap san hoa don mau BH-2026-0001 giong tren de bai
    hoa_don mau("BH-2026-0001", "16/03/2026", "Nguyen Van An",
                "123 Tran Phu, Quan Ba Dinh, Ha Noi", "0912 345 678",
                "", 0, "Tien mat", "");
    mau.them_hang(hang_hoa("Ao so mi nam trang size L", "Cai", 2, 450000));
    mau.them_hang(hang_hoa("Quan jean slim fit xanh dam", "Cai", 1, 680000));
    mau.them_hang(hang_hoa("That lung da bo nguyen mieng", "Cai", 1, 320000));
    ds_hd[so_hd++] = mau;
}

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

double SystemInterface::nhap_so_thuc(const string& tb) {
    double x;
    while (true) {
        cout << tb;
        cin >> x;
        if (!cin.fail() && x >= 0) {
            cin.ignore(1000, '\n');
            return x;
        }
        cout << "Loi: Vui long nhap so >= 0!\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

string SystemInterface::nhap_chuoi(const string& tb) {
    string s;
    cout << tb;
    getline(cin, s);
    return s;
}

int SystemInterface::tim_hd(const string& shd) const {
    for (int i = 0; i < so_hd; ++i) {
        if (ds_hd[i].lay_so_hd() == shd) return i;
    }
    return -1;
}

bool SystemInterface::trung_so_hd(const string& shd) const {
    return tim_hd(shd) != -1;
}

string SystemInterface::sinh_so_hd() {
    string ma = "BH-2026-";
    for (int i = 0; i < 4; ++i) {
        ma += char('0' + rand() % 10);
    }
    return ma;
}

void SystemInterface::runMenu() {
    int chon;
    while (true) {
        cout << "\n===== QUAN LY HOA DON BAN HANG =====\n";
        cout << "1. Tao hoa don moi\n";
        cout << "2. Them hang hoa vao hoa don\n";
        cout << "3. Xoa hoa don\n";
        cout << "4. Xoa hang hoa khoi hoa don\n";
        cout << "5. Hien thi tat ca hoa don\n";
        cout << "6. Hien thi hoa don theo So HD\n";
        cout << "7. Tim hoa don theo ten khach hang\n";
        cout << "8. Bao cao doanh thu trung binh\n";
        cout << "9. Thoat\n";
        chon = nhap_so("Chon: ");

        switch (chon) {
            case 1: {
                if (so_hd >= MAX_HD) {
                    cout << "He thong da dat toi da " << MAX_HD << " hoa don!\n";
                    break;
                }
                string shd = nhap_chuoi("So HD: ");
                if (shd.empty() || trung_so_hd(shd)) {
                    string ma_moi;
                    do {
                        ma_moi = sinh_so_hd();
                    } while (trung_so_hd(ma_moi));
                    cout << "Canh bao: So HD trung/trong! Tu dong gan: " << ma_moi << "\n";
                    shd = ma_moi;
                }
                string ngay = nhap_chuoi("Ngay (dd/mm/yyyy): ");
                string khach = nhap_chuoi("Ban cho: ");
                string dc = nhap_chuoi("Dia chi: ");
                string dt = nhap_chuoi("Dien thoai: ");
                string mst = nhap_chuoi("MST (Enter de bo qua): ");
                double thue = nhap_so_thuc("Thue GTGT (%): ");
                string tt = nhap_chuoi("Thanh toan (Tien mat/Chuyen khoan/Quet the/Khac): ");
                string gc = nhap_chuoi("Ghi chu: ");

                ds_hd[so_hd] = hoa_don(shd, ngay, khach, dc, dt, mst, thue, tt, gc);
                so_hd++;
                cout << "Da tao hoa don " << shd << "\n";
                break;
            }
            case 2: {
                if (so_hd == 0) {
                    cout << "Chua co hoa don nao! Vui long tao hoa don truoc.\n";
                    break;
                }
                string shd = nhap_chuoi("Nhap So HD can them hang: ");
                int idx = tim_hd(shd);
                if (idx == -1) {
                    cout << "Khong tim thay hoa don " << shd << "\n";
                    break;
                }
                if (ds_hd[idx].isFull()) {
                    cout << "Hoa don da day (toi da 15 mat hang)!\n";
                    break;
                }
                string ten = nhap_chuoi("Ten hang hoa / dich vu: ");
                string dvt = nhap_chuoi("DVT: ");
                int sl = nhap_so("So luong: ");
                while (sl <= 0) {
                    cout << "So luong phai lon hon 0!\n";
                    sl = nhap_so("So luong: ");
                }
                double gia = nhap_so_thuc("Don gia: ");

                hang_hoa h(ten, dvt, sl, gia);
                ds_hd[idx].them_hang(h);
                cout << "Da them hang | Thanh tien: " << fixed << setprecision(0) << h.tinh_thanh_tien() << "\n";
                break;
            }
            case 3: {
                string shd = nhap_chuoi("So HD can xoa: ");
                int idx = tim_hd(shd);
                if (idx == -1) {
                    cout << "Khong tim thay hoa don " << shd << "\n";
                } else {
                    for (int i = idx; i < so_hd - 1; ++i) {
                        ds_hd[i] = ds_hd[i + 1];
                    }
                    so_hd--;
                    cout << "Da xoa hoa don " << shd << "\n";
                }
                break;
            }
            case 4: {
                string shd = nhap_chuoi("So HD: ");
                int idx = tim_hd(shd);
                if (idx == -1) {
                    cout << "Khong tim thay hoa don " << shd << "\n";
                    break;
                }
                ds_hd[idx].hien_thi();
                int stt = nhap_so("STT dong hang can xoa: ");
                cout << (ds_hd[idx].xoa_hang(stt) ? "Da xoa dong hang\n" : "STT khong hop le\n");
                break;
            }
            case 5: {
                if (so_hd == 0) {
                    cout << "Chua co hoa don nao trong he thong.\n";
                    break;
                }
                for (int i = 0; i < so_hd; ++i) {
                    ds_hd[i].hien_thi();
                    cout << "--------------------------------------------------\n";
                }
                break;
            }
            case 6: {
                string shd = nhap_chuoi("So HD: ");
                int idx = tim_hd(shd);
                if (idx == -1) cout << "Khong tim thay hoa don " << shd << "\n";
                else ds_hd[idx].hien_thi();
                break;
            }
            case 7: {
                string ten = nhap_chuoi("Ten khach hang: ");
                int dem = 0;
                for (int i = 0; i < so_hd; ++i) {
                    if (ds_hd[i].lay_ten_khach().find(ten) != string::npos) {
                        ds_hd[i].hien_thi();
                        dem++;
                    }
                }
                if (dem == 0) cout << "Khong tim thay hoa don nao!\n";
                break;
            }
            case 8: {
                if (so_hd == 0) {
                    cout << "Chua co du lieu hoa don.\n";
                    break;
                }
                double tong = 0;
                for (int i = 0; i < so_hd; ++i) {
                    tong += ds_hd[i].tong_thanh_toan();
                }
                cout << so_hd << " hoa don | Tong doanh thu: " << fixed << setprecision(0) << tong
                     << " | TB: " << tong / so_hd << "\n";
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
