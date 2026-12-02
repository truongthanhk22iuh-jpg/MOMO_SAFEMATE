# MoMo SafeMate

**Người bạn đồng hành bảo vệ an toàn giao dịch**

MoMo SafeMate là website hỗ trợ kiểm tra rủi ro trước khi chuyển tiền, được xây dựng trong khuôn khổ cuộc thi MoMo, thời gian thực hiện từ 22/11/2026 đến 03/12/2026. Sản phẩm thuộc nhánh Trợ lý thanh toán, kết hợp chủ đề Chống lừa đảo.

- Địa chỉ trải nghiệm: https://momo-safemate.vercel.app
- Mã nguồn: https://github.com/truongthanhk22iuh-jpg/MOMO_SAFEMATE
- Đội thi: 2MORROW — Mã đội: TD26-XNFUMX

## 1. Giới thiệu thành viên

Sản phẩm là bài dự thi của đội **2MORROW** (mã đội TD26-XNFUMX).

| Họ và tên | MSSV | Vai trò | Trường |
| --- | --- | --- | --- |
| Mai Quỳnh Thy | 2653401200126 | Trưởng nhóm | Trường Đại học Luật TP.HCM |
| Nguyễn Mạnh Trường Thành | 26661901 | Thành viên | Trường Đại học Công Nghiệp TP.HCM |

Nhóm có hai thành viên, vì vậy công việc không chia theo từng mảng khép kín mà được phân bổ theo giai đoạn: nghiên cứu đề bài và khảo sát người dùng ở đầu dự án, thiết kế và lập trình ở giai đoạn giữa, kiểm thử và hoàn thiện hồ sơ ở giai đoạn cuối. Cách tổ chức này buộc mỗi thành viên phải nắm được toàn bộ sản phẩm thay vì chỉ phần việc của mình, qua đó hạn chế tình trạng giao diện, nội dung và logic kiểm tra không khớp nhau ở khâu tích hợp.

## 2. Khai báo cách chạy

### 2.1. Chạy trang web

- Cách 1 — dùng trực tuyến: truy cập https://momo-safemate.vercel.app, không cần cài đặt và không cần đăng nhập.
- Cách 2 — chạy cục bộ: tải mã nguồn về máy và mở tệp `index.html` bằng một trình duyệt hiện đại (Chrome, Edge hoặc Firefox). Toàn bộ việc phân tích diễn ra ngay trên trình duyệt; nếu cần, có thể chạy qua một máy chủ tĩnh đơn giản như tiện ích Live Server trên VS Code.

### 2.2. Chạy chương trình C++ (`backend.cpp`)

Chương trình nhận nội dung và số tiền qua tham số dòng lệnh, rồi in ra một đối tượng JSON gồm điểm rủi ro (`score`), mức kết luận (`level`) và danh sách dấu hiệu phát hiện được (`findings`):

```bash
g++ -std=c++11 backend.cpp -o backend
./backend "Chuyen coc 500000 ngay trong 10 phut keo het phong" 500000
```

Nếu biên dịch bằng Dev-C++, cần thêm tham số `-std=c++11` trong Tools → Compiler Options, vì Dev-C++ mặc định biên dịch theo chuẩn C++ cũ.

## 3. Công nghệ sử dụng

| Thành phần | Công nghệ |
| --- | --- |
| Giao diện | HTML, CSS, JavaScript |
| Xử lí kiểm tra | JavaScript trên trình duyệt; C++ cho chương trình xử lí độc lập |
| Quản lí mã nguồn | GitHub |
| Triển khai | Vercel |
| Font chữ | Be Vietnam Pro, JetBrains Mono (Google Fonts) |
| Cơ chế kiểm tra | Hệ thống dựa trên quy tắc (rule-based), chạy hoàn toàn trên trình duyệt |

## 4. Khai báo tài sản, thư viện mã nguồn mở và công cụ AI

### 4.1. Tài sản có sẵn được sử dụng

| Tài sản | Nguồn gốc / giấy phép |
| --- | --- |
| Logo MoMo SafeMate | Nhóm tự thiết kế |
| Font chữ Be Vietnam Pro | Google Fonts — giấy phép SIL Open Font License 1.1 |
| Font chữ JetBrains Mono | Google Fonts — giấy phép SIL Open Font License 1.1 |
| Bộ icon trên trang | SVG vẽ trực tiếp trong mã nguồn (inline), tham khảo phong cách của các bộ icon miễn phí trên SVGRepo |
| Nội dung trang, tình huống mẫu, văn bản hướng dẫn | Nhóm tự biên soạn |

### 4.2. Thư viện mã nguồn mở

- Trang web không sử dụng thư viện hay framework JavaScript/CSS của bên thứ ba; toàn bộ giao diện và logic kiểm tra được viết bằng HTML, CSS và JavaScript thuần.
- Chương trình `backend.cpp` chỉ sử dụng thư viện chuẩn của ngôn ngữ C++, không phụ thuộc thư viện bên ngoài.
- Hai font chữ khai báo tại mục 4.1 là tài sản mở theo giấy phép SIL Open Font License 1.1.

### 4.3. Công cụ AI đã dùng

- **Muse** (trợ lý AI của Meta): hỗ trợ trong quá trình phát triển — viết và rà soát mã nguồn, biên soạn nội dung trang web, lập tài liệu kiểm thử.
- Khi vận hành, sản phẩm **không tích hợp mô hình AI và không gọi bất kì API AI nào**. Bộ kiểm tra là hệ thống dựa trên quy tắc do nhóm thiết kế và gán trọng số, chạy hoàn toàn trên trình duyệt của người dùng. Công cụ AI chỉ tham gia ở khâu xây dựng, không tham gia vào kết quả kiểm tra.

## 5. Cam kết an toàn và giới hạn

SafeMate không yêu cầu mật khẩu, mã OTP, số thẻ đầy đủ hay thông tin đăng nhập ở bất kì ô nhập nào, và khuyến khích người dùng che bớt số điện thoại, số tài khoản trước khi dán nội dung. Việc phân tích diễn ra trên trình duyệt; lịch sử kiểm tra chỉ tồn tại trong lần mở trang hiện tại. Chuyển tiền cho kẻ lừa đảo không có nút hoàn tác — nhận định này là lí do sản phẩm tồn tại, nhưng nó cũng đặt ra giới hạn rõ ràng cho chính sản phẩm: SafeMate hỗ trợ người dùng dừng lại và xác minh, còn quyết định cuối cùng luôn thuộc về người dùng.

## 6. Cấu trúc mã nguồn

| Tệp | Nội dung |
| --- | --- |
| `index.html` | Cấu trúc và nội dung toàn bộ trang |
| `style.css` | Định dạng giao diện, bố cục và hiển thị trên điện thoại |
| `script.js` | Logic trích xuất thông tin, chấm điểm, hiển thị kết quả và lịch sử |
| `backend.cpp` | Bản cài đặt C++ của cùng bộ quy tắc chấm điểm |
| `bang-kiem-thu-input-output.md` | Bảng ca kiểm thử đầu vào — đầu ra của bộ quy tắc |
| `README.md` | Tài liệu hướng dẫn chạy và khai báo của dự án |

