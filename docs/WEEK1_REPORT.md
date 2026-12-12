# Báo cáo tiến độ Tuần 1

**Đề tài:** Combinatorial Generation: Permutations, Combinations, and Subsets
**Môn:** DASA240179E_01FIE - GVHD: Huỳnh Xuân Phụng
**Sinh viên:** [HỌ TÊN] - MSSV [MSSV] (làm cá nhân)
**Repo GitHub:** [DÁN LINK REPO] - tag `week1-report`

## 1. Tình trạng phần tiếp nối vòng 1

Đề tài giả định vòng 1 đã hoàn thành, nhưng hiện tại em chưa có mã nguồn của vòng 1. Vì vậy trong tuần 1 em xây dựng lại nền tảng gồm bộ sinh tổ hợp thứ tự từ điển, bộ sinh tập con mã Gray và CLI, đồng thời cài thêm bộ sinh hoán vị (yêu cầu 2) để không bị chậm tiến độ.

## 2. Công việc đã làm trong tuần 1

- [x] Tạo repo, cấu trúc thư mục, README hướng dẫn build/chạy
- [x] Cài bộ sinh tổ hợp thứ tự từ điển (`LexCombinations`)
- [x] Cài bộ sinh tập con theo mã Gray (`GraySubsets`)
- [x] Cài bộ sinh hoán vị Algorithm L (`Permutations`), xử lý được cả dãy có phần tử trùng
- [x] Viết bộ kiểm tra tự động (`verify.hpp`) và chương trình test (`tests/test_all.cpp`)
- [x] CLI: in các phần tử đầu, đo chi phí, chạy kiểm thử
- [x] Bộ đếm phép toán (`Stats`) để chuẩn bị cho yêu cầu 3
- [x] Bản nháp bất biến (mục 5)

## 3. Thiết kế tóm tắt

Mỗi bộ sinh có cùng giao diện: `reset()`, `next()` (trả về `false` khi hết) và `current()`, nên bộ kiểm tra và CLI dùng chung được cho cả ba. Mỗi bộ sinh có `stats()` để đếm số phép toán.

| Bộ sinh | Ý tưởng | Thứ tự |
|---|---|---|
| Tổ hợp C(n,k) | Tìm vị trí phải nhất còn tăng được, tăng 1, đặt lại phần đuôi | Từ điển |
| Tập con 2^n | Phần tử thứ i là `i ^ (i >> 1)`, mỗi bước đảo bit thấp nhất bằng 1 của i | Mã Gray |
| Hoán vị n! | Algorithm L: tìm j, tìm l, đổi chỗ, đảo đuôi | Từ điển |

## 4. Bằng chứng

### 4.1. Ví dụ nhỏ tự dò tay (hand-trace) và so với chương trình

- **C(4,2):** {0,1}, {0,2}, {0,3}, {1,2}, {1,3}, {2,3}
- **Tập con n=3 theo mã Gray:** i = 0..7 cho `i ^ (i>>1)` = 0, 1, 3, 2, 6, 7, 5, 4 (nhị phân 000, 001, 011, 010, 110, 111, 101, 100; hai dòng liên tiếp khác nhau đúng 1 bit)
- **Hoán vị n=3:** 012, 021, 102, 120, 201, 210

[CHÈN ẢNH HAND-TRACE TRÊN GIẤY CỦA BẠN VÀO ĐÂY, và ảnh output chương trình]

### 4.2. Kết quả kiểm thử tự động

[DÁN OUTPUT `.\test_all.exe` CỦA BẠN VÀO ĐÂY, dòng cuối phải là "13/13 nhóm kiểm tra đạt"]

Quy mô đã kiểm tra: tổ hợp C(20,10) và C(25,12) (hơn 5,2 triệu), tập con n=24 (hơn 16,7 triệu), hoán vị n=10 và n=11 (hơn 39,9 triệu), đối chiếu từng bước với `std::next_permutation`.

### 4.3. Số liệu chi phí sơ bộ (xem trước cho yêu cầu 3)

[DÁN OUTPUT `.\combgen.exe cost ...` TRÊN MÁY BẠN. Ví dụ chạy thử khi viết code:]

| Bộ sinh | Số phần tử | Phép toán TB / phần tử | Lớn nhất 1 phần tử |
|---|---|---|---|
| Tổ hợp C(25,12) | 5.200.300 | 2,71 | 23 |
| Tập con n=24 | 16.777.216 | 1,00 | 1 |
| Hoán vị n=10 | 3.628.800 | 2,62 | 21 |

Nhận xét sơ bộ: chi phí trung bình mỗi phần tử gần như không đổi dù chi phí lớn nhất của một bước có thể lên tới cỡ n, phù hợp với nhận định O(1) amortized. Em sẽ phân tích kỹ hơn ở tuần 3.

## 5. Bản nháp bất biến (sẽ hoàn thiện ở tuần 2)

- **Tổ hợp:** trước mỗi lần gọi `next()`, `c` là tổ hợp hợp lệ (tăng nghiêm ngặt, trong [0,n)) và tất cả tổ hợp nhỏ hơn nó theo thứ tự từ điển đã được sinh. Bước cập nhật tạo ra tổ hợp nhỏ nhất lớn hơn `c`, nên thứ tự đúng và không bỏ sót.
- **Tập con Gray:** phần tử thứ i là `i ^ (i>>1)`. Hai số liên tiếp i-1 và i chỉ khác nhau ở dãy bit thấp (từ bit thấp nhất bằng 1 của i trở xuống), và sau phép dịch XOR thì chỉ còn đúng bit đó thay đổi. Vì `i -> i ^ (i>>1)` là song ánh trên [0, 2^n), mỗi tập con xuất hiện đúng 1 lần.
- **Hoán vị Algorithm L:** hoán vị kế tiếp là hoán vị nhỏ nhất lớn hơn hoán vị hiện tại, vì đoạn đuôi sau vị trí j đang giảm dần (là hoán vị lớn nhất của phần đuôi), nên phải tăng a[j] lên giá trị nhỏ nhất lớn hơn nó rồi sắp đuôi tăng dần (đảo đoạn đuôi).

## 6. Khó khăn

- Chưa có mã nguồn vòng 1 nên phải làm lại phần nền.
- [BẠN GHI THÊM KHÓ KHĂN THỰC TẾ CỦA MÌNH]

## 7. Kế hoạch tuần 2

- Hoàn thiện chứng minh bất biến cho cả ba bộ sinh (viết đầy đủ, chặt chẽ).
- Thêm CMake, mở rộng CLI.
- Viết chương trình benchmark riêng, bắt đầu đo chi phí từng phần tử.
- Thêm test edge case và test quy mô lớn còn thiếu (ví dụ n=12 cho hoán vị nếu khả thi).
- Bắt đầu đọc TAOCP mục 7.2.1 để chọn tính chất sẽ tái hiện (yêu cầu 4).

## 8. Sử dụng AI

Xem `docs/AI_USAGE_LOG.md`.
