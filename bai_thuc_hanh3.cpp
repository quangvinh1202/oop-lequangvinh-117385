#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <ctime>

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
    int suc_chua;
    int so_xe_hien_tai;
    phuong_tien** ds_xe;

    void mo_rong_suc_chua(int suc_chua_moi);

public:
    bai_xe();
    bai_xe(int ma, char kt);
    ~bai_xe();
    bai_xe(const bai_xe& other);
    bai_xe& operator=(const bai_xe& other);

    int lay_ma() const;
    int lay_suc_chua() const;
    int lay_so_xe() const;
    bool con_cho() const;
    bool them(const phuong_tien& v);
    bool xoa(int ma_xe);
    bool chua(int ma_xe) const;
    void hien_thi() const;
    bool co_loai(string loai, int& dem, double& tong) const;
};

bai_xe::bai_xe() : ma_bai(0), kich_thuoc('S'), suc_chua(1), so_xe_hien_tai(0) {
    ds_xe = new phuong_tien*[suc_chua];
    ds_xe[0] = nullptr;
}

bai_xe::bai_xe(int ma, char kt) : ma_bai(ma), kich_thuoc(kt), so_xe_hien_tai(0) {
    suc_chua = (kich_thuoc == 'S') ? 1 : (kich_thuoc == 'M') ? 2 : 3;
    ds_xe = new phuong_tien*[suc_chua];
    for (int i = 0; i < suc_chua; ++i) {
        ds_xe[i] = nullptr;
    }
}

bai_xe::~bai_xe() {
    for (int i = 0; i < so_xe_hien_tai; ++i) {
        delete ds_xe[i];
        ds_xe[i] = nullptr;
    }
    delete[] ds_xe;
    ds_xe = nullptr;
}

bai_xe::bai_xe(const bai_xe& other) {
    ma_bai = other.ma_bai;
    kich_thuoc = other.kich_thuoc;
    suc_chua = other.suc_chua;
    so_xe_hien_tai = other.so_xe_hien_tai;

    ds_xe = new phuong_tien*[suc_chua];
    for (int i = 0; i < suc_chua; ++i) {
        ds_xe[i] = nullptr;
    }
    for (int i = 0; i < so_xe_hien_tai; ++i) {
        ds_xe[i] = new phuong_tien(*other.ds_xe[i]);
    }
}

bai_xe& bai_xe::operator=(const bai_xe& other) {
    if (this == &other) return *this;

    for (int i = 0; i < so_xe_hien_tai; ++i) {
        delete ds_xe[i];
        ds_xe[i] = nullptr;
    }
    delete[] ds_xe;

    ma_bai = other.ma_bai;
    kich_thuoc = other.kich_thuoc;
    suc_chua = other.suc_chua;
    so_xe_hien_tai = other.so_xe_hien_tai;

    ds_xe = new phuong_tien*[suc_chua];
    for (int i = 0; i < suc_chua; ++i) {
        ds_xe[i] = nullptr;
    }
    for (int i = 0; i < so_xe_hien_tai; ++i) {
        ds_xe[i] = new phuong_tien(*other.ds_xe[i]);
    }
    return *this;
}

void bai_xe::mo_rong_suc_chua(int suc_chua_moi) {
    phuong_tien** ds_moi = new phuong_tien*[suc_chua_moi];
    for (int i = 0; i < suc_chua_moi; ++i) {
        ds_moi[i] = nullptr;
    }
    for (int i = 0; i < so_xe_hien_tai; ++i) {
        ds_moi[i] = ds_xe[i];
    }
    delete[] ds_xe;
    ds_xe = ds_moi;
    suc_chua = suc_chua_moi;
    cout << "-> Bai " << ma_bai << " da mo rong suc chua len " << suc_chua << " xe!\n";
}

int bai_xe::lay_ma() const { return ma_bai; }
int bai_xe::lay_suc_chua() const { return suc_chua; }
int bai_xe::lay_so_xe() const { return so_xe_hien_tai; }
bool bai_xe::con_cho() const { return so_xe_hien_tai < suc_chua; }

bool bai_xe::them(const phuong_tien& v) {
    if (so_xe_hien_tai == suc_chua) {
        mo_rong_suc_chua(suc_chua * 2);
    }
    ds_xe[so_xe_hien_tai] = new phuong_tien(v);
    so_xe_hien_tai++;
    return true;
}

bool bai_xe::xoa(int ma_xe) {
    int vitri = -1;
    for (int i = 0; i < so_xe_hien_tai; ++i) {
        if (ds_xe[i] != nullptr && ds_xe[i]->lay_ma_xe() == ma_xe) {
            vitri = i;
            break;
        }
    }
    if (vitri == -1) return false;

    delete ds_xe[vitri];
    ds_xe[vitri] = nullptr;

    for (int i = vitri; i < so_xe_hien_tai - 1; ++i) {
        ds_xe[i] = ds_xe[i + 1];
    }
    ds_xe[so_xe_hien_tai - 1] = nullptr;
    so_xe_hien_tai--;
    return true;
}

bool bai_xe::chua(int ma_xe) const {
    for (int i = 0; i < so_xe_hien_tai; ++i) {
        if (ds_xe[i] != nullptr && ds_xe[i]->lay_ma_xe() == ma_xe) return true;
    }
    return false;
}

void bai_xe::hien_thi() const {
    cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
         << so_xe_hien_tai << "/" << suc_chua << " xe\n";
    for (int i = 0; i < so_xe_hien_tai; ++i) {
        if (ds_xe[i] != nullptr) ds_xe[i]->hien_thi();
    }
}

bool bai_xe::co_loai(string loai, int& dem, double& tong) const {
    dem = 0;
    tong = 0;
    for (int i = 0; i < so_xe_hien_tai; ++i) {
        if (ds_xe[i] != nullptr && ds_xe[i]->lay_loai_xe() == loai) {
            ++dem;
            tong += ds_xe[i]->tinh_phi();
        }
    }
    return dem > 0;
}

class SystemInterface {
private:
    int suc_chua_bai;
    int so_bai_hien_tai;
    bai_xe** ds_bai;

    void mo_rong_he_thong(int suc_chua_moi);
    int tim_bai(int ma_bai) const;
    bool trung_ma_bai(int ma_bai) const;
    bool trung_ma_xe(int ma_xe) const;
    int tao_ma_ngau_nhien() const;

public:
    SystemInterface();
    ~SystemInterface();
    SystemInterface(const SystemInterface& other);
    SystemInterface& operator=(const SystemInterface& other);

    void runMenu();
};

SystemInterface::SystemInterface() : suc_chua_bai(5), so_bai_hien_tai(0) {
    ds_bai = new bai_xe*[suc_chua_bai];
    for (int i = 0; i < suc_chua_bai; ++i) {
        ds_bai[i] = nullptr;
    }
}

SystemInterface::~SystemInterface() {
    for (int i = 0; i < so_bai_hien_tai; ++i) {
        delete ds_bai[i];
        ds_bai[i] = nullptr;
    }
    delete[] ds_bai;
    ds_bai = nullptr;
}

SystemInterface::SystemInterface(const SystemInterface& other) {
    suc_chua_bai = other.suc_chua_bai;
    so_bai_hien_tai = other.so_bai_hien_tai;

    ds_bai = new bai_xe*[suc_chua_bai];
    for (int i = 0; i < suc_chua_bai; ++i) {
        ds_bai[i] = nullptr;
    }
    for (int i = 0; i < so_bai_hien_tai; ++i) {
        ds_bai[i] = new bai_xe(*other.ds_bai[i]);
    }
}

SystemInterface& SystemInterface::operator=(const SystemInterface& other) {
    if (this == &other) return *this;

    for (int i = 0; i < so_bai_hien_tai; ++i) {
        delete ds_bai[i];
        ds_bai[i] = nullptr;
    }
    delete[] ds_bai;

    suc_chua_bai = other.suc_chua_bai;
    so_bai_hien_tai = other.so_bai_hien_tai;

    ds_bai = new bai_xe*[suc_chua_bai];
    for (int i = 0; i < suc_chua_bai; ++i) {
        ds_bai[i] = nullptr;
    }
    for (int i = 0; i < so_bai_hien_tai; ++i) {
        ds_bai[i] = new bai_xe(*other.ds_bai[i]);
    }
    return *this;
}

void SystemInterface::mo_rong_he_thong(int suc_chua_moi) {
    bai_xe** ds_moi = new bai_xe*[suc_chua_moi];
    for (int i = 0; i < suc_chua_moi; ++i) {
        ds_moi[i] = nullptr;
    }
    for (int i = 0; i < so_bai_hien_tai; ++i) {
        ds_moi[i] = ds_bai[i];
    }
    delete[] ds_bai;
    ds_bai = ds_moi;
    suc_chua_bai = suc_chua_moi;
    cout << "-> He thong da mo rong suc chua len " << suc_chua_bai << " bai do!\n";
}

int SystemInterface::tim_bai(int ma_bai) const {
    for (int i = 0; i < so_bai_hien_tai; ++i) {
        if (ds_bai[i] != nullptr && ds_bai[i]->lay_ma() == ma_bai) {
            return i;
        }
    }
    return -1;
}

bool SystemInterface::trung_ma_bai(int ma_bai) const {
    return tim_bai(ma_bai) != -1;
}

bool SystemInterface::trung_ma_xe(int ma_xe) const {
    for (int i = 0; i < so_bai_hien_tai; ++i) {
        if (ds_bai[i] != nullptr && ds_bai[i]->chua(ma_xe)) {
            return true;
        }
    }
    return false;
}

int SystemInterface::tao_ma_ngau_nhien() const {
    return 100 + rand() % 900;
}

void SystemInterface::runMenu() {
    int chon;
    while (true) {
        cout << "\n===== QUAN LY BAI DO XE (GIAI DOAN 3) =====\n";
        cout << "1. Tao bai do\n";
        cout << "2. Them xe\n";
        cout << "3. Xoa bai do\n";
        cout << "4. Lay xe ra\n";
        cout << "5. Hien thi tat ca bai do\n";
        cout << "6. Hien thi xe theo bai\n";
        cout << "7. Liet ke xe theo loai\n";
        cout << "8. Bao cao phi trung binh\n";
        cout << "9. Thoat\n";
        cout << "Chon: ";

        if (!(cin >> chon)) {
            cout << "Sai dinh dang! Vui long nhap so.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (chon) {
            case 1: {
                if (so_bai_hien_tai == suc_chua_bai) {
                    mo_rong_he_thong(suc_chua_bai * 2);
                }
                int ma;
                char kt;
                cout << "Ma bai: ";
                while (!(cin >> ma)) {
                    cout << "Nhap sai! Nhap lai ma bai: ";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
                if (trung_ma_bai(ma)) {
                    do {
                        ma = tao_ma_ngau_nhien();
                    } while (trung_ma_bai(ma));
                    cout << "Canh bao: Ma bai bi trung! Tu dong gan ma moi: " << ma << "\n";
                }
                cout << "Kich thuoc (S/M/L): ";
                cin >> kt;
                while (kt != 'S' && kt != 'M' && kt != 'L') {
                    cout << "Chi nhap S, M hoac L: ";
                    cin >> kt;
                }
                ds_bai[so_bai_hien_tai] = new bai_xe(ma, kt);
                so_bai_hien_tai++;
                cout << "Da tao bai " << ma << "\n";
                break;
            }
            case 2: {
                if (so_bai_hien_tai == 0) {
                    cout << "Chua co bai do nao! Hay tao bai truoc.\n";
                    break;
                }
                int ma, gio, tg;
                string loai;
                cout << "Ma xe: ";
                while (!(cin >> ma)) {
                    cout << "Nhap sai! Nhap lai ma xe: ";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
                if (trung_ma_xe(ma)) {
                    do {
                        ma = tao_ma_ngau_nhien();
                    } while (trung_ma_xe(ma));
                    cout << "Canh bao: Ma xe bi trung! Tu dong gan ma moi: " << ma << "\n";
                }
                cout << "Loai (Car/Motorcycle/Bicycle): ";
                cin >> loai;
                cout << "Gio vao (0-23): ";
                while (!(cin >> gio) || gio < 0 || gio > 23) {
                    cout << "Nhap sai! Nhap gio vao (0-23): ";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
                cout << "Thoi luong (1-23): ";
                while (!(cin >> tg) || tg < 1 || tg > 23) {
                    cout << "Nhap sai! Nhap thoi luong (1-23): ";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }

                phuong_tien v(ma, loai, gio, tg);
                int vitri_bai = 0;
                for (int i = 0; i < so_bai_hien_tai; ++i) {
                    if (ds_bai[i]->con_cho()) {
                        vitri_bai = i;
                        break;
                    }
                }
                ds_bai[vitri_bai]->them(v);
                cout << "Da them xe " << ma << " vao bai " << ds_bai[vitri_bai]->lay_ma()
                     << " | Phi: $" << fixed << setprecision(2) << v.tinh_phi() << "\n";
                break;
            }
            case 3: {
                int ma;
                cout << "Ma bai can xoa: ";
                cin >> ma;
                int vitri = tim_bai(ma);
                if (vitri == -1) {
                    cout << "Khong tim thay bai " << ma << "\n";
                } else {
                    delete ds_bai[vitri];
                    ds_bai[vitri] = nullptr;
                    for (int i = vitri; i < so_bai_hien_tai - 1; ++i) {
                        ds_bai[i] = ds_bai[i + 1];
                    }
                    ds_bai[so_bai_hien_tai - 1] = nullptr;
                    so_bai_hien_tai--;
                    cout << "Da xoa bai " << ma << "\n";
                }
                break;
            }
            case 4: {
                int ma;
                cout << "Ma xe can lay ra: ";
                cin >> ma;
                bool ok = false;
                for (int i = 0; i < so_bai_hien_tai; ++i) {
                    if (ds_bai[i] != nullptr && ds_bai[i]->xoa(ma)) {
                        ok = true;
                        break;
                    }
                }
                cout << (ok ? "Da lay xe ra\n" : "Khong tim thay xe\n");
                break;
            }
            case 5: {
                if (so_bai_hien_tai == 0) {
                    cout << "Chua co bai do nao.\n";
                } else {
                    for (int i = 0; i < so_bai_hien_tai; ++i) {
                        if (ds_bai[i] != nullptr) ds_bai[i]->hien_thi();
                    }
                }
                break;
            }
            case 6: {
                int ma;
                cout << "Ma bai: ";
                cin >> ma;
                int vitri = tim_bai(ma);
                if (vitri != -1 && ds_bai[vitri] != nullptr) {
                    ds_bai[vitri]->hien_thi();
                } else {
                    cout << "Khong tim thay bai " << ma << "\n";
                }
                break;
            }
            case 7: {
                string loai;
                cout << "Loai xe: ";
                cin >> loai;
                int dem;
                double tong;
                bool co = false;
                for (int i = 0; i < so_bai_hien_tai; ++i) {
                    if (ds_bai[i] != nullptr && ds_bai[i]->co_loai(loai, dem, tong)) {
                        ds_bai[i]->hien_thi();
                        co = true;
                    }
                }
                if (!co) cout << "Khong co xe loai " << loai << "\n";
                break;
            }
            case 8: {
                string loai_arr[3] = {"Car", "Motorcycle", "Bicycle"};
                for (int t = 0; t < 3; ++t) {
                    int dem = 0;
                    double tong = 0;
                    int d;
                    double s;
                    for (int i = 0; i < so_bai_hien_tai; ++i) {
                        if (ds_bai[i] != nullptr) {
                            ds_bai[i]->co_loai(loai_arr[t], d, s);
                            dem += d;
                            tong += s;
                        }
                    }
                    cout << loai_arr[t] << ": ";
                    if (dem == 0) cout << "khong co xe\n";
                    else cout << dem << " xe | TB: $" << fixed << setprecision(2) << tong / dem << "\n";
                }
                break;
            }
            case 9:
                cout << "Da giai phong bo nho va thoat chuong trinh.\n";
                return;
            default:
                cout << "Lua chon khong hop le! Vui long chon 1-9.\n";
        }
    }
}

int main() {
    srand(time(0));
    SystemInterface sys;
    sys.runMenu();
    return 0;
}