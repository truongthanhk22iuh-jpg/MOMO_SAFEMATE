// ============================================================================
//  MoMo SafeMate - Backend C++ (ban NHAP TAY tu ban phim, C++98)
//  Giong het backend-devcpp.cpp, chi khac cach nhap: chuong trinh tu hoi
//  noi dung va so tien ngay trong cua so chay, khong can tham so dong lenh
//  (khong can vao Execute -> Parameters nua). Bam F11, go noi dung, Enter,
//  go so tien (0 neu khong co), Enter la ra ket qua JSON.
//  --------------------------------------------------------------------------
//  Ban nay cho ra ket qua JSON GIONG HET backend.cpp goc, nhung viet theo
//  chuan C++98 de bien dich duoc ngay trong Dev-C++ (MinGW GCC 4.9.2) ma
//  khong can doi cai dat chuan ngon ngu. Ban goc can -std=c++11 tro len.
//
//  Cach chay (phai chay tu cmd/Terminal, co tham so):
//    backend.exe "Chuyen coc 500000 ngay trong 10 phut keo het phong" 500000
//  Dau ra la JSON: { amount_found, risk_score, level, signals[] }
// ============================================================================

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

struct Signal {
    std::string code;    // ma dau hieu
    std::string message; // giai thich cho nguoi dung
    int weight;          // diem rui ro cong them
};

// Chuyen chuoi ve chu thuong (chi xu ly ASCII).
static std::string toLower(const std::string& s) {
    std::string r = s;
    for (size_t i = 0; i < r.size(); ++i)
        r[i] = (char)std::tolower((unsigned char)r[i]);
    return r;
}

static bool contains(const std::string& text, const std::string& kw) {
    return text.find(kw) != std::string::npos;
}

static bool containsAny(const std::string& text, const char* kws[], int n) {
    for (int i = 0; i < n; ++i)
        if (contains(text, kws[i])) return true;
    return false;
}

// Trich xuat so tien lon nhat dang "500000" / "500.000" tu noi dung.
static long long extractAmount(const std::string& text) {
    long long best = 0;
    std::string digits;
    for (size_t i = 0; i <= text.size(); ++i) {
        if (i < text.size() && (std::isdigit((unsigned char)text[i]) || text[i] == '.')) {
            if (text[i] != '.') digits += text[i];
        } else {
            if (digits.size() >= 5) { // so tien VND thuong >= 10.000
                long long v = std::strtoll(digits.c_str(), NULL, 10);
                if (v > best) best = v;
            }
            digits.clear();
        }
    }
    return best;
}

static void addSignal(std::vector<Signal>& signals, int& score,
                      const std::string& code, const std::string& msg, int w) {
    Signal s;
    s.code = code;
    s.message = msg;
    s.weight = w;
    signals.push_back(s);
    score += w;
}

int main() {
    std::string content;
    std::cout << "Nhap noi dung giao dich: ";
    std::getline(std::cin, content);

    std::string amountLine;
    std::cout << "Nhap so tien ban khai bao (0 neu khong co): ";
    std::getline(std::cin, amountLine);
    long long formAmount = std::strtoll(amountLine.c_str(), NULL, 10);

    std::string t = toLower(content);

    std::vector<Signal> signals;
    int score = 0;

    // 1) Dau hieu cuc ky nguy hiem: yeu cau OTP / mat khau
    const char* kwOtp[] = {"otp", "ma xac thuc", "mat khau", "password"};
    if (containsAny(t, kwOtp, 4))
        addSignal(signals, score, "OTP_REQUEST",
            "Noi dung co yeu cau cung cap ma OTP/mat khau. Khong bao gio "
            "chia se OTP hay mat khau cho bat ky ai.", 60);

    // 2) Hoi thuc chuyen tien gap
    const char* kwUrg[] = {"ngay", "gap", "trong 10 phut", "trong 30 phut",
                           "keo het", "het phong", "het hang", "chi con",
                           "nhanh tay", "khong thi"};
    if (containsAny(t, kwUrg, 10))
        addSignal(signals, score, "URGENCY",
            "Ben nhan tao ap luc thoi gian, thuc chuyen tien gap - dau "
            "hieu can xac minh them truoc khi chuyen.", 25);

    // 3) Yeu cau coc/dong phi truoc ma dieu kien khong ro
    const char* kwPre[] = {"coc", "dat coc", "dong truoc",
                           "chuyen truoc", "ung truoc", "phi"};
    const char* kwCond[] = {"hoan coc", "hoan tien", "hop dong",
                            "bien nhan", "dieu kien", "cam ket"};
    bool asksPrepay = containsAny(t, kwPre, 6);
    bool hasCondition = containsAny(t, kwCond, 6);
    if (asksPrepay && !hasCondition)
        addSignal(signals, score, "PREPAY_NO_TERMS",
            "Yeu cau tra tien truoc nhung khong neu dieu kien hoan tien/"
            "hoan coc hay chung tu - can hoi ro truoc khi chuyen.", 20);

    // 4) Gia re bat thuong
    const char* kwCheap[] = {"re nhat", "gia soc", "giam 70", "giam 80", "giam 90",
                             "x thanh ly", "thanh ly gap"};
    if (containsAny(t, kwCheap, 7))
        addSignal(signals, score, "TOO_CHEAP",
            "Muc gia/uu dai re bat thuong so voi thi truong - can doi "
            "chieu gia va kiem tra hang that.", 15);

    // 5) Thong tin qua thieu
    long long found = extractAmount(t);
    if (content.size() < 60 && found == 0 && formAmount == 0)
        addSignal(signals, score, "INSUFFICIENT_INFO",
            "Noi dung qua ngan, thieu so tien/dieu kien - chua du can cu "
            "de danh gia, can hoi them thong tin.", 15);

    // 6) Lech so tien giua form va noi dung
    if (formAmount > 0 && found > 0 && found != formAmount)
        addSignal(signals, score, "AMOUNT_MISMATCH",
            "So tien trong noi dung khac so tien ban khai bao - can doi "
            "chieu lai truoc khi chuyen.", 15);

    if (score > 100) score = 100;
    std::string level = (score >= 50) ? "RUI_RO_CAO"
                        : (score >= 20) ? "CAN_XAC_MINH_THEM"
                                        : "TUONG_DOI_RO";

    std::cout << "{\n";
    std::cout << "  \"amount_found\": " << (found > 0 ? found : formAmount) << ",\n";
    std::cout << "  \"risk_score\": " << score << ",\n";
    std::cout << "  \"level\": \"" << level << "\",\n";
    std::cout << "  \"signals\": [";
    for (size_t i = 0; i < signals.size(); ++i) {
        if (i) std::cout << ",";
        std::cout << "\n    {\"code\": \"" << signals[i].code
                  << "\", \"weight\": " << signals[i].weight
                  << ", \"message\": \"" << signals[i].message << "\"}";
    }
    if (!signals.empty()) std::cout << "\n  ";
    std::cout << "],\n";
    std::cout << "  \"disclaimer\": \"Ket qua chi la ho tro tham khao, "
                 "khong xac minh danh tinh va khong bao dam giao dich an toan.\"\n";
    std::cout << "}\n";
    return 0;
}
