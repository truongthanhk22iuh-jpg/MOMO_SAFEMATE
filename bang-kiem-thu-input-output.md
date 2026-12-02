# Bảng kiểm thử Input / Output — MoMo SafeMate (Backend C++)

Cách dùng: chạy bản backend-nhap-tay.cpp, nhập đúng cột Input (nội dung + số tiền), đối chiếu kết quả chương trình in ra với cột "Output kỳ vọng". Toàn bộ Output kỳ vọng dưới đây đã được chạy thử bằng chính code của chương trình, không phải tính tay.

| STT | INPUT — Nội dung giao dịch | INPUT — Số tiền | OUTPUT — Số tiền tìm được | OUTPUT — Điểm | OUTPUT — Mức | OUTPUT — Dấu hiệu |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | Cho thue phong tro 2000000/thang, co hop dong, dat coc 1000000 se hoan coc khi tra phong | 2000000 | 2000000 | 0 | TUONG_DOI_RO | — |
| 2 | Chuyen coc 500000 ngay trong 10 phut keo het phong | 500000 | 500000 | 45 | CAN_XAC_MINH_THEM | URGENCY, PREPAY_NO_TERMS |
| 3 | Gui ma OTP de xac nhan nhan tien ngay | 0 | 0 | 100 | RUI_RO_CAO | OTP_REQUEST, URGENCY, INSUFFICIENT_INFO |
| 4 | Ben ban yeu cau gui ma otp va mat khau de xac nhan don hang cua ban hom nay | 0 | 0 | 60 | RUI_RO_CAO | OTP_REQUEST |
| 5 | Gia soc giam 80 thanh ly gap chi con 2 cai | 0 | 0 | 55 | RUI_RO_CAO | URGENCY, TOO_CHEAP, INSUFFICIENT_INFO |
| 6 | mua ao | 0 | 0 | 15 | TUONG_DOI_RO | INSUFFICIENT_INFO |
| 7 | Phong 2000000 chuyen truoc 1000000 co hop dong hoan coc | 1500000 | 2000000 | 15 | TUONG_DOI_RO | AMOUNT_MISMATCH |
| 8 | Dat coc 300000 giu phong cho ban | 300000 | 300000 | 20 | CAN_XAC_MINH_THEM | PREPAY_NO_TERMS |
| 9 | Thanh ly gia soc, dat coc 500000 | 400000 | 500000 | 50 | RUI_RO_CAO | PREPAY_NO_TERMS, TOO_CHEAP, AMOUNT_MISMATCH |
| 10 | Chuyen 750000 ngay cho minh de giu suat hoc, co bien nhan day du | 750000 | 750000 | 25 | CAN_XAC_MINH_THEM | URGENCY |
| 11 | Gui ma otp ngay, chuyen coc truoc 200000 keo het suat | 200000 | 200000 | 100 | RUI_RO_CAO | OTP_REQUEST, URGENCY, PREPAY_NO_TERMS |
| 12 | Gia phong 500.000 dat coc 200.000 co hop dong | 500000 | 500000 | 0 | TUONG_DOI_RO | — |
| 13 | Ban oi cho minh hoi gia phong con trong thang nay khong a | 0 | 0 | 15 | TUONG_DOI_RO | INSUFFICIENT_INFO |
| 14 | Dong phi bao hiem 450000 truoc ngay 30, co hop dong va bien nhan cua truong | 450000 | 450000 | 25 | CAN_XAC_MINH_THEM | URGENCY |

## Các điểm cần quan tâm

**Quy đổi mức:**

- Điểm < 20 → TUONG_DOI_RO
- 20–49 → CAN_XAC_MINH_THEM
- Từ 50 → RUI_RO_CAO
- Điểm tối đa 100

**Ca 8 và ca 9 kiểm tra đúng biên:**

- 20 điểm là điểm thấp nhất của mức Cần xác minh thêm
- 50 điểm là điểm thấp nhất của mức Rủi ro cao

- Ca 11: ba dấu hiệu cộng lại là 60 + 25 + 20 = 105, chương trình chặn ở 100.
- Ca 12: số tiền viết dạng 500.000 (dấu chấm) vẫn đọc đúng thành 500000.
- Ca 14: nội dung có hợp đồng, biên nhận nhưng vẫn bị +25 URGENCY vì chứa từ "ngay" (trong "ngay 30") - đây là giới hạn của cách khớp từ khoá, khi thuyết trình nên nêu rõ.
- Lưu ý: Backend C++ khớp từ khoá theo dạng không dấu, nên các ca kiểm thử đều viết không dấu như trên.

**Điểm từng dấu hiệu:**

- OTP_REQUEST +60
- URGENCY +25
- PREPAY_NO_TERMS +20
- TOO_CHEAP +15
- INSUFFICIENT_INFO +15
- AMOUNT_MISMATCH +15
