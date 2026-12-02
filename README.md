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

## 2. Lí do nghiên cứu

Đề tài xuất phát từ một nghịch lí quen thuộc trong giao dịch trực tuyến của sinh viên: số tiền trong mỗi lần chuyển thường không lớn, song quyết định lại được đưa ra rất nhanh và dựa trên lượng thông tin ít ỏi. Một khoản cọc phòng trọ vài trăm nghìn đồng, một món đồ cũ được rao rẻ hơn giá thị trường hay một khoản phí tham gia hoạt động đều đủ sức khiến người mua ngại kiểm tra thêm, vì tâm lí sợ chậm chân sẽ mất cơ hội thường lấn át sự thận trọng cần thiết.

Trong khi đó, rủi ro hiếm khi bộc lộ một cách rõ ràng. Nó nằm ở những chi tiết dễ bị đọc lướt qua: yêu cầu chuyển tiền trong thời hạn rất ngắn, điều kiện đặt cọc không được nêu cụ thể, người nhận không đối chiếu được với chủ phòng hoặc cửa hàng được nhắc tới, hoặc yêu cầu cung cấp mã OTP vốn không thuộc về bất kì giao dịch chuyển tiền thông thường nào. Người dùng không thiếu cảnh giác một cách tuyệt đối; họ thiếu một khoảng dừng đủ ngắn và một công cụ đủ cụ thể để rà soát lại trước khi bấm nút chuyển.

Đặt vấn đề theo hướng đó, nhóm nhận thấy khâu trước thanh toán là thời điểm can thiệp có ý nghĩa nhất. Sau khi tiền đã chuyển, việc xử lí hậu quả trở nên khó khăn và phần lớn nằm ngoài khả năng của người dùng. Ngược lại, nếu dấu hiệu bất thường được chỉ ra kèm căn cứ ngay trước thời điểm quyết định, người dùng vẫn còn nguyên quyền lựa chọn: hỏi thêm, đối chiếu lại hoặc dừng giao dịch. Đây cũng là điểm khiến đề tài khớp với định hướng của cuộc thi: sản phẩm trợ lí phải tạo ra giá trị thực tế trong hoạt động thanh toán, thay vì chỉ trình diễn công nghệ.

Phạm vi đề tài vừa sức với một nhóm sinh viên trong 12 ngày. Sản phẩm không thực hiện chuyển tiền thật, không truy cập tài khoản MoMo hay ngân hàng và không xác minh danh tính người nhận. Giới hạn này được xác định ngay từ đầu, để nguồn lực tập trung vào chức năng cốt lõi là phân tích nội dung và hướng dẫn xác minh.

## 3. Mục tiêu

Mục tiêu chung của dự án là xây dựng một công cụ kiểm tra trước chuyển tiền mà người dùng sẵn sàng sử dụng trong tình huống thật, tức là nhanh, không đòi hỏi đăng nhập và cho ra kết quả đọc hiểu được ngay, thay vì một bản trình diễn chỉ hoạt động với dữ liệu mẫu.

Từ mục tiêu chung đó, nhóm đặt ra bốn mục tiêu cụ thể:
- Thứ nhất, trích xuất đúng các dữ kiện người dùng cần nhìn lại, gồm loại giao dịch, số tiền, người nhận và thời hạn, kể cả khi các dữ kiện này nằm rải rác trong một đoạn tin nhắn dài. 
- Thứ hai, nhận diện các dấu hiệu bất thường và gắn mỗi dấu hiệu với một mức điểm cùng lí do trích từ chính nội dung đầu vào, để người dùng tự đánh giá được căn cứ của cảnh báo. 
- Thứ ba, chuyển kết quả phân tích thành hành động tiếp theo: danh sách câu hỏi nên hỏi bên nhận tiền và những thông tin cần đối chiếu trước khi chuyển. 
- Thứ tư, giữ cho sản phẩm trung thực về giới hạn của nó — kết quả chỉ có ý nghĩa tham khảo, không kết luận một cá nhân là đối tượng lừa đảo và không bảo đảm bất kì giao dịch nào an toàn tuyệt đối.

## 4. Phương pháp nghiên cứu và xây dựng sản phẩm

### 4.1. Khảo sát nhu cầu và thu thập tình huống

Nhóm bắt đầu bằng việc đọc kĩ yêu cầu cuộc thi, xác định nhánh đề tài và phạm vi phiên bản đầu tiên, sau đó khảo sát nhanh sinh viên về những tình huống chuyển tiền thường gặp: đặt cọc thuê trọ, mua bán đồ cũ, mua hàng trực tuyến và đóng phí hoạt động. Kết quả khảo sát được dùng để chọn ra các tình huống tiêu biểu làm dữ liệu kiểm thử, thay vì xây dựng chức năng dựa trên giả định của người lập trình. Cách làm này giúp bộ dấu hiệu rủi ro bám vào tình huống sinh viên thực sự gặp, chẳng hạn áp lực đặt cọc giữ phòng trong ngày, thay vì những kịch bản lừa đảo xa lạ với đời sống của họ.

### 4.2. Phân tích dấu hiệu và xây dựng cơ chế chấm điểm

Từ các tình huống thu thập được, nhóm tách từng dấu hiệu thành một quy tắc riêng: yêu cầu chuyển tiền gấp, đòi mã OTP, yêu cầu đóng phí trước, người nhận mập mờ, giá rẻ bất thường, thiếu thông tin cần thiết và một số dấu hiệu khác. Mỗi quy tắc được gán một trọng số điểm tương ứng với mức độ nghiêm trọng, trong đó yêu cầu liên quan đến OTP giữ trọng số cao nhất vì đây là dấu hiệu gần như không xuất hiện trong giao dịch hợp lệ.

Tổng điểm rủi ro được giới hạn ở mức 100 và quy về ba mức kết luận: dưới 20 điểm là tương đối rõ, từ 20 đến 49 điểm là cần xác minh thêm, từ 50 điểm trở lên là rủi ro cao. Việc chọn cơ chế chấm điểm theo quy tắc, thay vì để hệ thống tự đưa ra nhận định tự do, xuất phát từ yêu cầu về tính kiểm chứng được: cùng một nội dung đầu vào phải luôn cho cùng một kết quả, và mọi điểm số đều truy ngược được về dấu hiệu cụ thể đã kích hoạt nó. Nhờ vậy, nhóm kiểm thử được từng quy tắc và bảo vệ được kết quả trước hội đồng.

### 4.3. Thiết kế và xây dựng sản phẩm

Quá trình xây dựng đi theo trình tự giao diện trước, logic sau. Trang web được tổ chức thành các phần nối tiếp nhau theo đúng hành trình của người dùng: giới thiệu vấn đề, nhận diện dấu hiệu bất thường, công cụ kiểm tra, giải thích ba mức kết luận, hướng dẫn sử dụng, câu hỏi thường gặp và cam kết an toàn. Phần logic kiểm tra được viết bằng JavaScript để chạy trực tiếp trên trình duyệt và bằng C++ ở phía chương trình xử lí độc lập, với cùng một bộ quy tắc và cùng ngưỡng điểm, nhằm đối chiếu kết quả giữa hai bản cài đặt.

### 4.4. Kiểm thử và đánh giá

Sản phẩm được kiểm thử bằng bộ ca kiểm thử đầu vào — đầu ra xây dựng từ các tình huống đã khảo sát, gồm tình huống bình thường, tình huống có dấu hiệu rủi ro và tình huống thiếu dữ liệu. Nhóm chú ý riêng đến các trường hợp biên: ca đạt đúng 20 điểm và đúng 50 điểm để xác nhận việc phân mức không lệch tại ngưỡng, ca có tổng điểm vượt 100 để xác nhận cơ chế chặn trần, và ca số tiền được viết kèm dấu chấm phân cách để xác nhận khả năng trích xuất. Tiêu chí đánh giá không dừng ở việc chương trình chạy không lỗi; một ca chỉ được xem là đạt khi mức kết luận, điểm số và lí do đưa ra cùng khớp với kì vọng, đồng thời hệ thống không tự suy diễn thêm dữ kiện mà nội dung đầu vào không hề nhắc tới.

### 4.5. Triển khai và hoàn thiện

Sau kiểm thử, sản phẩm được đưa lên môi trường trực tuyến để người dùng và hội đồng truy cập bằng đường link công khai, mã nguồn được quản lí trên GitHub và tách khỏi trang web dành cho người dùng cuối. Giai đoạn cuối dành cho việc rà soát nội dung, thống nhất thuật ngữ trên toàn bộ trang và chuẩn bị hồ sơ dự thi gồm slide, video giới thiệu và tài liệu hướng dẫn.

## 5. Chức năng chính

Người dùng chọn loại giao dịch, nhập số tiền và người nhận nếu có, rồi dán nguyên văn nội dung yêu cầu chuyển tiền vào biểu mẫu. Hệ thống trích xuất thông tin, chấm điểm rủi ro, hiển thị kết luận theo ba mức kèm lí do và câu hỏi gợi ý, đồng thời cho phép xem lại các lần kiểm tra trong cùng phiên mở trang và tải báo cáo dạng văn bản. Ba tình huống mẫu được cài sẵn để người dùng thử ngay mà không cần tự chuẩn bị dữ liệu.

## 6. Cách chạy

### 6.1. Chạy trang web

- Cách 1 — dùng trực tuyến: truy cập https://momo-safemate.vercel.app, không cần cài đặt và không cần đăng nhập.
- Cách 2 — chạy cục bộ: tải mã nguồn về máy và mở tệp `index.html` bằng một trình duyệt hiện đại (Chrome, Edge hoặc Firefox). Toàn bộ việc phân tích diễn ra ngay trên trình duyệt; nếu cần, có thể chạy qua một máy chủ tĩnh đơn giản như tiện ích Live Server trên VS Code.

### 6.2. Chạy chương trình C++ (`backend.cpp`)

Chương trình nhận nội dung và số tiền qua tham số dòng lệnh, rồi in ra một đối tượng JSON gồm điểm rủi ro (`score`), mức kết luận (`level`) và danh sách dấu hiệu phát hiện được (`findings`):

```bash
g++ -std=c++11 backend.cpp -o backend
./backend "Chuyen coc 500000 ngay trong 10 phut keo het phong" 500000
```

Nếu biên dịch bằng Dev-C++, cần thêm tham số `-std=c++11` trong Tools → Compiler Options, vì Dev-C++ mặc định biên dịch theo chuẩn C++ cũ.

## 7. Công nghệ sử dụng

| Thành phần | Công nghệ |
| --- | --- |
| Giao diện | HTML, CSS, JavaScript |
| Xử lí kiểm tra | JavaScript trên trình duyệt; C++ cho chương trình xử lí độc lập |
| Quản lí mã nguồn | GitHub |
| Triển khai | Vercel |
| Font chữ | Be Vietnam Pro, JetBrains Mono (Google Fonts) |
| Cơ chế kiểm tra | Hệ thống dựa trên quy tắc (rule-based), chạy hoàn toàn trên trình duyệt |

## 8. Khai báo tài sản, thư viện mã nguồn mở và công cụ AI

### 8.1. Tài sản có sẵn được sử dụng

| Tài sản | Nguồn gốc / giấy phép |
| --- | --- |
| Logo MoMo SafeMate | Nhóm tự thiết kế |
| Font chữ Be Vietnam Pro | Google Fonts — giấy phép SIL Open Font License 1.1 |
| Font chữ JetBrains Mono | Google Fonts — giấy phép SIL Open Font License 1.1 |
| Bộ icon trên trang | SVG vẽ trực tiếp trong mã nguồn (inline), tham khảo phong cách của các bộ icon miễn phí trên SVGRepo |
| Nội dung trang, tình huống mẫu, văn bản hướng dẫn | Nhóm tự biên soạn |

### 8.2. Thư viện mã nguồn mở

- Trang web không sử dụng thư viện hay framework JavaScript/CSS của bên thứ ba; toàn bộ giao diện và logic kiểm tra được viết bằng HTML, CSS và JavaScript thuần.
- Chương trình `backend.cpp` chỉ sử dụng thư viện chuẩn của ngôn ngữ C++, không phụ thuộc thư viện bên ngoài.
- Hai font chữ khai báo tại mục 8.1 là tài sản mở theo giấy phép SIL Open Font License 1.1.

### 8.3. Công cụ AI đã dùng

- **Muse** (trợ lý AI của Meta): hỗ trợ trong quá trình phát triển — viết và rà soát mã nguồn, biên soạn nội dung trang web, lập tài liệu kiểm thử.
- Khi vận hành, sản phẩm **không tích hợp mô hình AI và không gọi bất kì API AI nào**. Bộ kiểm tra là hệ thống dựa trên quy tắc do nhóm thiết kế và gán trọng số, chạy hoàn toàn trên trình duyệt của người dùng. Công cụ AI chỉ tham gia ở khâu xây dựng, không tham gia vào kết quả kiểm tra.

## 9. Cam kết an toàn và giới hạn

SafeMate không yêu cầu mật khẩu, mã OTP, số thẻ đầy đủ hay thông tin đăng nhập ở bất kì ô nhập nào, và khuyến khích người dùng che bớt số điện thoại, số tài khoản trước khi dán nội dung. Việc phân tích diễn ra trên trình duyệt; lịch sử kiểm tra chỉ tồn tại trong lần mở trang hiện tại. Chuyển tiền cho kẻ lừa đảo không có nút hoàn tác — nhận định này là lí do sản phẩm tồn tại, nhưng nó cũng đặt ra giới hạn rõ ràng cho chính sản phẩm: SafeMate hỗ trợ người dùng dừng lại và xác minh, còn quyết định cuối cùng luôn thuộc về người dùng.

## 10. Cấu trúc mã nguồn

| Tệp | Nội dung |
| --- | --- |
| `index.html` | Cấu trúc và nội dung toàn bộ trang |
| `style.css` | Định dạng giao diện, bố cục và hiển thị trên điện thoại |
| `script.js` | Logic trích xuất thông tin, chấm điểm, hiển thị kết quả và lịch sử |
| `backend.cpp` | Bản cài đặt C++ của cùng bộ quy tắc chấm điểm |
| `bang-kiem-thu-input-output.md` | Bảng ca kiểm thử đầu vào — đầu ra của bộ quy tắc |
| `README.md` | Tài liệu giới thiệu, hướng dẫn chạy và khai báo của dự án |

## 11. Hướng phát triển

Các ý cần phát triển của sản phẩm gồm:

- **Xử lí ngữ cảnh và câu phủ định trong khâu nhận diện dấu hiệu.** Quy tắc đối chiếu từ khóa hiện có thể cộng điểm chưa chính xác khi từ khóa xuất hiện trong câu phủ định hoặc trong lời khuyên, chẳng hạn "không cần chuyển gấp" hay "đừng gửi mã OTP cho ai". Việc cần làm là kiểm tra vùng văn bản quanh từ khóa trước khi kích hoạt quy tắc, đồng thời bổ sung các mẫu câu loại trừ, để những ca thuộc nhóm này không còn bị cộng điểm sai trong khi các ca rủi ro thật vẫn giữ nguyên điểm số.
- **Mở rộng bộ ca kiểm thử từ phản hồi thực tế.** Mỗi tình huống người dùng phản ánh là kết quả chưa hợp lí sẽ được ẩn thông tin cá nhân, viết lại thành một ca kiểm thử gồm đầu vào, điểm số kì vọng và mức kết luận kì vọng, rồi đưa vào bộ kiểm thử chung. Trước mỗi lần điều chỉnh trọng số, toàn bộ bộ ca được chạy lại để bảo đảm thay đổi mới không làm sai lệch những trường hợp đã đúng trước đó.
- **Rà soát trọng số theo nhóm dấu hiệu.** Trọng số hiện tại được gán dựa trên mức độ nghiêm trọng suy xét từ tình huống mẫu. Khi số ca kiểm thử tăng lên, nhóm sẽ thống kê những dấu hiệu thường xuất hiện đơn lẻ nhưng bị đánh giá quá nặng hoặc quá nhẹ, từ đó điều chỉnh từng mức điểm và ghi lại lí do điều chỉnh trong tài liệu đi kèm mã nguồn.
- **Trích xuất chữ từ ảnh chụp màn hình (OCR).** Người dùng hiện phải tự gõ hoặc dán nội dung, trong khi phần lớn tin nhắn yêu cầu chuyển tiền đến dưới dạng ảnh chụp cuộc trò chuyện. Hướng triển khai là cho phép tải ảnh lên, trích xuất phần chữ ngay trên trình duyệt, hiển thị lại để người dùng đọc và sửa trước khi phân tích. Bước xác nhận trung gian này là bắt buộc, bởi một kí tự bị OCR đọc sai ở phần số tiền hoặc số tài khoản có thể làm lệch toàn bộ kết quả.
- **Phân tích nhiều đoạn trao đổi trong cùng một giao dịch.** Thay vì kiểm tra từng tin nhắn rời rạc, biểu mẫu sẽ cho phép dán nhiều đoạn theo thứ tự thời gian; hệ thống hợp nhất thành một nội dung duy nhất và đối chiếu sự nhất quán giữa các đoạn, chẳng hạn số tiền thay đổi giữa hai lần nhắn hoặc người nhận ở đoạn sau khác với người được giới thiệu ở đoạn đầu. Những điểm không nhất quán này hiện chưa nằm trong bộ quy tắc và là nguồn rủi ro mà cách kiểm tra đơn lẻ bỏ sót.
- **Lưu lịch sử theo lựa chọn của người dùng.** Lịch sử hiện chỉ tồn tại trong lần mở trang. Hướng thay đổi là lưu trữ cục bộ trên chính thiết bị của người dùng, chỉ kích hoạt khi người dùng đồng ý, chỉ giữ phần tóm tắt gồm loại giao dịch, số tiền, điểm số và mức kết luận — không giữ nguyên văn nội dung đã dán — kèm nút xóa toàn bộ. Cách lưu này giữ được sự tiện lợi cho người kiểm tra nhiều lần mà không tạo ra một kho dữ liệu nhạy cảm ở phía hệ thống.
- **Tích hợp mô hình ngôn ngữ có kiểm soát.** Mô hình ngôn ngữ qua API đảm nhiệm phần đọc hiểu những nội dung dài, diễn đạt vòng vo hoặc dùng tiếng lóng mà đối chiếu từ khóa khó bao quát, còn điểm số và mức kết luận vẫn do bộ quy tắc quyết định dựa trên các dấu hiệu đã trích xuất — mô hình không thay thế bộ quy tắc. Đầu ra của mô hình phải tuân theo một cấu trúc cố định, khóa truy cập được đặt ở phía máy chủ thay vì mã nguồn công khai, và mọi kết quả mới đều phải chạy qua bộ ca kiểm thử chung trước khi đưa vào sử dụng. Nếu kết quả của mô hình không ổn định hơn bộ quy tắc hiện tại trên cùng một bộ dữ liệu, nhóm giữ nguyên phương án cũ, bởi tiêu chí lựa chọn là độ tin cậy đo được chứ không phải mức độ mới của công nghệ.

Bảy hướng trên cùng theo một nguyên tắc: một công cụ cảnh báo cho kết quả thiếu nhất quán giữa các lần kiểm tra sẽ làm mất niềm tin nhanh hơn bất kì tính năng mới nào bù đắp được, nên mọi bổ sung đều phải được kiểm chứng trên dữ liệu cụ thể trước khi trở thành một phần của sản phẩm.
