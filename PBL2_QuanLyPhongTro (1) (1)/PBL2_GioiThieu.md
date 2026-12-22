# PBL2 — Quản lý phòng trọ

Ứng dụng C++11, Win32 API thuần, LinkedList tự cài và dữ liệu TXT. Bản này bổ sung cấp tài khoản riêng, hồ sơ CCCD/địa chỉ, diện tích/sức chứa, lịch sử lưu trú, CRUD có ràng buộc và nhập/xuất trọn bộ dữ liệu. Phần nhận diện “LANDLORD | Chu Tro Mau” đã bỏ khỏi đầu bảng. Nút **Cap tai khoan** lên ngay tab Khach Thue và Nguoi Quan Ly của chủ trọ; khi thêm hồ sơ mới còn có lời mời cấp tài khoản ngay.

## Chạy trên Windows

1. Giải nén **toàn bộ** ZIP. Bản Ready có `QuanLyPhongTro.exe` chạy sẵn cho Windows 64 bit; bản Source cần biên dịch.
2. Giữ `Data/` và `QuanLyPhongTro.exe.manifest` cạnh `QuanLyPhongTro.exe`. Chương trình tự đặt thư mục làm việc theo vị trí exe.
3. Đăng nhập chủ trọ **CT01 / 123456**. Các tài khoản khác trong bảng bên dưới.
4. Để biên dịch, cài MinGW-w64 có g++ trong PATH rồi chạy `BienDich_PBL2.bat`.

```bat
g++ -std=c++11 -Wall -Wextra -Wpedantic main.cpp Models\*.cpp DAL\*.cpp BLL\*.cpp UI\*.cpp -o QuanLyPhongTro.exe -mwindows -static-libgcc -static-libstdc++ -lcomctl32 -lgdi32 -luser32 -lcomdlg32
```

Dev-C++/Code::Blocks: tạo Windows Application, bật C++11, thêm các cpp của Models/DAL/BLL/UI và main.cpp, liên kết bốn thư viện Win32 trên. **Không thêm Tests/check.cpp hoặc gui_main.cpp cũ** vì có hàm main riêng. Không cần Qt hay thư viện bên ngoài. File manifest đặt UTF-8 cho các API A trên Windows 10 phiên bản 1903 trở lên; giữ tên manifest theo đúng tên exe. Nhãn dùng tiếng Việt không dấu, dữ liệu có dấu cần lưu UTF-8.

| Vai trò | Mã | Mật khẩu | Phạm vi |
|---|---|---|---|
| Chủ trọ | CT01 | 123456 | Tất cả |
| Quản lý | QL01 | 123456 | Khu A |
| Quản lý | QL02 | 123456 | Khu B |
| Khách thuê | KH01 | 123456 | Phòng P101, đại diện |
| Khách thuê | KH02 | 123456 | Phòng P101, ở cùng |
| Hồ sơ mới | KH03 | **Chưa cấp tài khoản** | Giao QL01 phụ trách |

Tên, số điện thoại, CCCD trong Data là dữ liệu giả để chạy thử. Không coi CCCD giả là giấy tờ hợp lệ. Mật khẩu TXT là giới hạn của bản đồ án theo ràng buộc thư viện; chưa phù hợp triển khai chứa dữ liệu cá nhân thực tế.

## Cấu trúc

```text
PBL2_QuanLyPhongTro/
  Models/          Person, Tenant, Manager, Landlord, Room, Contract, Invoice,
                   Stay, Member, Report (mỗi lớp một h và cpp)
  DataStructures/  LinkedList.h
  DAL/             RoomDAL, PersonDAL, ContractDAL, InvoiceDAL, FileText
  BLL/             DataStore, Check, RoomBLL, PersonBLL, ContractBLL, InvoiceBLL
  UI/              LoginWindow, MainWindow, FormWindow, WindowTools
  Data/            rooms.txt, people.txt, contracts.txt, invoices.txt, stays.txt
  Tests/           check.cpp
  main.cpp         InitCommonControls và LoginWindow
  BienDich_PBL2.bat        Biên dịch ứng dụng
  KiemThu_PBL2.bat         Biên dịch và chạy kiểm thử BLL trên bản sao dữ liệu mẫu
  PBL2_DinhDangDuLieu.md    Thứ tự cột TXT, liên kết ID, sao lưu/phục hồi
  PBL2_HuongDan.md         Luồng thao tác, quyền và quy tắc tính tiền
  PBL2_GhiChuBaoVe.md        Giải thích OOP, CTDL, CRUD và giới hạn
  QuanLyPhongTro.exe.manifest
```

`Stay` lưu liên kết người–phòng–hợp đồng theo thời gian; không ghi lặp mã phòng hiện tại vào people.txt. `Member` chỉ trả thông tin công khai của người ở cùng. `Report` là kết quả BLL, không có file dữ liệu riêng. ContractDAL phụ trách cả contracts.txt và stays.txt nên vẫn có đúng bốn lớp DAL đọc/ghi dữ liệu.

File h có include guard, không dùng using namespace std. LinkedList là template nên định nghĩa trong h. FileText/Check/WindowTools là các hàm trong namespace, không phải lớp nghiệp vụ.

UI nhận chuỗi, gọi BLL, hiện kết quả và duyệt Node* nạp ListView. BLL kiểm tra quyền, tính tiền và gọi DAL; không trực tiếp mở file hay cin/cout. DAL chỉ chuyển đổi bản ghi và đọc/ghi bằng fstream. Việc chọn đường dẫn ở UI dùng hộp thoại Windows; không đọc dữ liệu ở UI.

## Thay exe bằng bản mới

Giữ bộ Data đang sử dụng. Sao lưu Data rồi thay QuanLyPhongTro.exe và QuanLyPhongTro.exe.manifest bằng bản mới; định dạng dữ liệu không đổi. Có thể giải nén vào thư mục khác để thử với dữ liệu mẫu trước.

## Nhập/xuất và lưu dữ liệu

- Khi mở ứng dụng, DAL đọc 5 file vào LinkedList. Mỗi thao tác thành công tự ghi ngay cả bộ, không cần nút Lưu riêng.
- Menu **Du lieu TXT → Xuat bo du lieu TXT**: chủ trọ chọn một thư mục khác Data; đặt tên file bất kỳ trong hộp thoại để chọn thư mục. Chương trình ghi đủ 5 tên chuẩn vào thư mục đó. Bộ đầy đủ có mật khẩu, chỉ chủ trọ được xuất. Nên chọn thư mục mới trống và kiểm tra thông báo thành công.
- **Nhap bo du lieu TXT**: chọn rooms.txt trong bộ đủ 5 file. Hệ thống đọc thử, kiểm tra định dạng và liên kết, hiện số lượng để xác nhận, rồi thay toàn bộ dữ liệu hiện tại. Đây là thay thế dữ liệu, không phải gộp. Tài khoản chủ trọ đang dùng phải còn tồn tại và mở trong bộ nhập.
- **Xuat bang dang xem ra TXT**: xuất báo cáo có tiêu đề, theo bộ lọc và quyền của người đăng nhập, không xuất mật khẩu. Báo cáo này **không** phải bộ dữ liệu có thể nhập lại. Chủ trọ ở tab hóa đơn xuất kèm thống kê cả tháng và năm.
- Trước khi ghi bộ chính, lưu trạng thái trước thao tác vào 5 file `.bak`; pending.txt đánh dấu đang ghi. Nếu ứng dụng bị đóng khi đang ghi, lần mở sau phục hồi **cả bộ** từ .bak. Không tự tạo file rỗng đè dữ liệu hỏng.
- Chủ trọ có thể chọn **Phuc hoi ban sao luu gan nhat**. Chỉ có một thế hệ sao lưu gần nhất; muốn giữ lâu hãy xuất riêng ra thư mục khác.
- Không mở hai phiên ứng dụng để cùng sửa một thư mục Data. Không sửa TXT lúc chương trình đang chạy.

Nếu muốn tạo dữ liệu mới từ đầu: sao lưu bộ đang có, tạo một thư mục `Data` trống cạnh exe rồi mở lại. Form khởi tạo chủ trọ tạo đủ 5 file; các file rỗng tự tay tạo sẵn không được coi là bộ dữ liệu hợp lệ. Nếu khởi tạo bị ghi dở, bộ .bak giữ hồ sơ chủ trọ vừa xác nhận để khôi phục.

Có hỗ trợ đọc định dạng v1 của dự án này. Chương trình không tự bịa CCCD/địa chỉ/diện tích/sức chứa thiếu; cần bổ sung trước nghiệp vụ mới. Ngày vào của thành viên từ v1 tạm lấy ngày bắt đầu hợp đồng vì dữ liệu cũ không lưu riêng; phải đối chiếu và sửa lịch sử nếu khác thực tế. Không mặc định hỗ trợ mọi file tải từ tài liệu tham khảo.

## Kiểm tra

Chạy `KiemThu_PBL2.bat` trên **Data mẫu nguyên gốc của bản này**. Nó sao chép sang Tests/RunData, Tests/EdgeData, Tests/YearData và xuất sang Tests/ExportData; không sửa Data đang dùng. Các thư mục thử này được xóa nội dung khi chạy lại. Bộ normal có 155 kiểm tra; script chạy tiếp chế độ edge có thêm 23 kiểm tra quyết toán, hợp đồng chưa bắt đầu, gia hạn và chống trả nhầm hợp đồng, rồi 6 kiểm tra thống kê năm. Xem PBL2_GhiChuBaoVe.md về các bộ kiểm tra bổ sung và giới hạn kiểm chứng.
