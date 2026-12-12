# combgen - Combinatorial Generation: Permutations, Combinations, Subsets

Đồ án cuối kỳ môn Data Structures and Algorithms (DASA240179E_01FIE).
Tham khảo: TAOCP Vol. 4A, mục 7.2.1 (Generating all tuples / permutations / combinations).

## Có gì trong repo (tuần 1)

| Thành phần | Mô tả |
|---|---|
| `include/combgen.hpp` | 3 bộ sinh: tổ hợp thứ tự từ điển, tập con mã Gray, hoán vị Algorithm L |
| `include/verify.hpp` | Hàm kiểm tra tự động (đủ số lượng, hợp lệ, đúng thứ tự, không trùng) |
| `tests/test_all.cpp` | Test hand-trace, edge case, kiểm tra quy mô lớn |
| `src/main.cpp` | CLI: in k phần tử đầu, đo chi phí, chạy bộ kiểm thử |
| `docs/` | Báo cáo tuần, nhật ký dùng AI |

## Build và chạy (Windows, g++ / MinGW, C++20)

```powershell
g++ -std=c++20 -O2 -Wall -Wextra -Iinclude tests/test_all.cpp -o test_all.exe
g++ -std=c++20 -O2 -Wall -Wextra -Iinclude src/main.cpp -o combgen.exe

.\test_all.exe                       # chạy toàn bộ kiểm thử
.\combgen.exe comb 5 3 --first 10    # 10 tổ hợp chập 3 của {0..4} đầu tiên
.\combgen.exe subset 4               # tập con theo mã Gray
.\combgen.exe perm 4 --first 10      # hoán vị
.\combgen.exe cost perm 10           # đo chi phí mỗi phần tử
.\combgen.exe verify                 # bộ kiểm tra tự động
```

## Ghi chú
- Phần tử được đánh số từ 0 (tập {0, ..., n-1}).
- Tập con biểu diễn bằng mặt nạ bit (n <= 62), in ra cả dạng tập và dạng nhị phân.
- Chi phí chung tính bằng `steps` (so sánh/gán) và `swaps` (hoán đổi), lấy từ bộ đếm `Stats`.
