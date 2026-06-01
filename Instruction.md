# Hướng Dẫn Hiện Thực & Checklist Bài Tập Lớn 2: Vua Hải Tặc - One Piece
## Học phần: Kỹ thuật Lập trình (CO1027) — HK2 (2025 - 2026)
### Trường Đại học Bách Khoa - ĐHQG-HCM | Khoa Khoa học và Kỹ thuật Máy tính

Tài liệu này tổng hợp toàn bộ cấu trúc hệ thống lớp, cơ chế vận hành trận chiến, quy tắc nghiệp vụ và lộ trình triển khai chi tiết giúp bạn xây dựng chính xác mô phỏng trận chiến giải cứu Nico Robin tại đảo **Enies Lobby**.

---

## 1. Các Quy Định Chung Cần Tuân Thủ
- **Làm tròn số:** Trong toàn bộ bài tập lớn, khi các giá trị tính toán cần làm tròn về số nguyên, bắt buộc **làm tròn lên** (ví dụ: dùng `ceil` hoặc công thức tương đương).
- **Ràng buộc khoảng giá trị:** Sau mỗi lần cập nhật, các chỉ số sau phải luôn được chuẩn hóa về khoảng giá trị hợp lệ:
  - `hp` (Nhân vật): `[0, maxHp]`
  - `hp` (Công trình): `[0, maxHP]`
  - `energy`, `morale`, `alarmLevel`, `rescueProgress`, `escapeProgress`: `[0, 100]`
  - `busterCallTimer`: Phải $\\ge 0$ (không được nhỏ hơn 0).
- **Cấu trúc dữ liệu bắt buộc:** - Sử dụng mảng động cho danh sách nhân vật và công trình trong lớp quản lý.
  - Sử dụng **Danh sách liên kết đơn** để quản lý thứ tự hành động (`turnOrder`).

---

## 2. Kiến Trúc Hệ Thống Lớp (Class Architecture)

### 2.1. Phân Cấp Nhân Vật (Character Hierarchy)

#### Lớp Cơ Sở Trừu Tượng: `Character`
Lớp cha của tất cả nhân vật trong chương trình.
- **Thuộc tính (`protected`):**
  - `string name`: Tên nhân vật.
  - `int hp`, `int maxHp`: Lượng máu hiện tại và tối đa.
  - `int atk`, `int def`: Chỉ số tấn công và phòng thủ cơ bản.
  - `int speed`: Tốc độ hành động.
  - `int energy`: Năng lượng dùng thi triển kỹ năng.
  - `bool alive`: Trạng thái còn khả năng chiến đấu.
- **Phương thức chính:**
  - `Constructor(name, hp, atk, def, speed, energy)`: Gán `maxHp = hp`. Nếu `hp > 0` thì `alive = true`, ngược lại `false`.
  - `virtual ~Character()`: Hàm hủy ảo.
  - `virtual int attack(Character* target, BattleContext& context) = 0;` (Tấn công thường lên nhân vật).
  - `virtual int specialSkill(Character* target, BattleContext& context) = 0;` (Kỹ năng đặc biệt lên nhân vật).
  - `virtual int attack(Building* target, BattleContext& context);` (Mặc định trả về 0, không gây sát thương lên công trình).
  - `virtual int specialSkill(Building* target, BattleContext& context);` (Mặc định trả về 0, không gây sát thương lên công trình).
  - `virtual void endTurn(BattleContext& context);` (Xử lý cuối lượt).
  - `void receiveDamage(int damage)`: Sát thương thực tế = `damage - def`. Nếu $\\le 0$ thì bỏ qua. Nếu `hp <= 0` sau khi nhận damage, gán `hp = 0` và `alive = false`.
  - Các getter: `isAlive()`, `getName()`, `getHP()`, `getEnergy()`.
  - Kiểm tra phe: `virtual bool isStrawHat() const;` (mặc định false), `virtual bool isCP9() const;` (mặc định false).
  - `virtual string str() const = 0;`

#### Phân Hệ Băng Mũ Rơm: `StrawHat` (Kế thừa `Character`)
- **Thuộc tính (`protected`):** `long long bounty` (tiền truy nã).
- **Hành vi đặc trưng:** Override `isStrawHat()` trả về `true`. Định dạng chuỗi `str()`:
  `StrawHat [name=<name>, hp=<hp>, atk=<atk>, def=<def>, speed=<speed>, energy=<energy>, bounty=<bounty>]` *(Không chứa khoảng trắng dư thừa)*.
- **Quy tắc chung:** Khi hạ gục một CP9, nếu lớp con không có mô tả riêng, mặc định `morale` tăng 5.

**Chi tiết các lớp con của `StrawHat`:**
1. **`Luffy`**:
   - `attack`: Sát thương phụ thuộc % máu hiện tại:
     - `hp > 50% maxHp`: Sát thương = `atk`.
     - `30% maxHp < hp <= 50% maxHp`: Sát thương = `atk + 15% atk` (làm tròn lên).
     - `hp <= 30% maxHp`: Sát thương = `atk + 30% atk` (làm tròn lên).
     - Nếu hạ gục mục tiêu, `morale` tăng thêm 5.
   - `specialSkill` (Gear Second): Tiêu hao `20` energy. Yêu cầu: `energy >= 20` và `hp >= 15% maxHp`. Sát thương = `200% atk`. Sau khi dùng, chỉ số của Luffy thay đổi: `speed += 15`, `atk += 15`; đồng thời `alarmLevel += 10`, và Luffy mất một lượng máu = `8% maxHp` (làm tròn lên).
   - `endTurn`: Nếu `hp <= 30% maxHp`, `morale += 3`. Nếu vừa hạ gục đối thủ trong lượt, hồi `5` energy.
2. **`Zoro`**:
   - `attack`: Sát thương = `atk + 20% def` của bản thân. Nếu mục tiêu có `hp < 40% maxHp` của nó, sát thương tăng thêm 15%.
   - `specialSkill`: Tiêu hao `15` energy. Sát thương = `220% atk`. Nếu mục tiêu có `hp < 50% maxHp`, sát thương kỹ năng tăng thêm 50%. Nếu hạ gục mục tiêu, hồi `8` energy và `morale += 4`.
   - `endTurn`: Nếu hạ gục mục tiêu trong lượt, `morale += 6` và chỉ số `atk` của Zoro tăng thêm 5%.
3. **`Sanji`**:
   - `attack`: Sát thương = `atk + 50% speed`. Nếu phòng thủ của đối phương thấp hơn Sanji, sát thương tăng thêm 10% (Không áp dụng quy tắc tăng 10% này đối với công trình).
   - `specialSkill`: Tiêu hao `18` energy. Sát thương = `210% atk`. Khi trúng đòn, mục tiêu bị giảm `8` phòng thủ (giảm `12` nếu mục tiêu là `Jabra`). Bỏ qua hiệu ứng giảm phòng thủ nếu mục tiêu là công trình.
   - `endTurn`: Nếu hạ đối thủ, `morale += 8` và `atk` tăng thêm 10%.
4. **`Nami`**:
   - `attack`: Sát thương = `atk`, bỏ qua 30% phòng thủ của mục tiêu. Nếu là công trình, sát thương chỉ bằng `50% atk`.
   - `specialSkill`: Tiêu hao `20` energy. Sát thương = `atk + 40`. Giảm tốc độ mục tiêu đi 10 đơn vị. Nếu mục tiêu là công trình, sát thương tăng thêm 50%. Sau khi dùng, `busterCallTimer += 1`, `alarmLevel -= 5`.
   - `endTurn`: Nếu hạ đối thủ, hồi `6` energy.
5. **`Chopper`**:
   - `attack`: Sát thương = `atk`.
   - `specialSkill`: Tiêu hao `15` energy. Chỉ dùng lên đồng đội băng Mũ Rơm đang có **máu thấp nhất**. Lượng máu hồi phục = `35 + 50% atk` của Chopper. Nếu mục tiêu hồi máu là `Luffy`, `morale += 5`.
   - `endTurn`: Không có hiệu ứng đặc biệt.
6. **`Usopp` (Sogeking)**:
   - `attack`: Sát thương = `atk`. Nếu tốc độ mục tiêu `< 50`, sát thương tăng thêm 20%. Nếu tấn công công trình, sát thương giảm chỉ còn `50% atk`.
   - `specialSkill`: Tiêu hao `16` energy. Sát thương = `80% atk`. Giảm tốc độ mục tiêu đi 12 đơn vị (bỏ qua nếu là công trình). Sau khi dùng, tăng `escapeProgress += 8`.
   - `endTurn`: Sau khi Sogeking tấn công, `morale` toàn đội tăng thêm 10 đơn vị.
7. **`Franky`**:
   - `attack`: Sát thương = `atk + 30% def`. Nếu mục tiêu thuộc phe CP9, sát thương tăng thêm 10%.
   - `specialSkill`: Có 2 kỹ năng dựa vào năng lượng hiện tại hoặc logic nghiệp vụ (sinh viên cần kiểm tra xem kỹ năng nào được ưu tiên lựa chọn dựa theo lượng năng lượng tiêu hao thích hợp):
     - *Strong Right:* Tiêu tốn `20` energy, gây sát thương = `180% atk`, giảm tốc độ mục tiêu đi 8 đơn vị (bỏ qua nếu là công trình). Nếu mục tiêu là `Lucci`, sát thương tăng thêm 20%.
     - *Coup de Vent:* Tiêu tốn `30` energy, gây sát thương = `120% atk` của Franky. Đặc biệt: Nếu mục tiêu là một `Building`, công trình đó **ngay lập tức bị phá hủy**.
   - `endTurn`: Nếu `hp > 70% maxHp`, phòng thủ tăng 5 đơn vị. Nếu `hp < 30% maxHp`, tấn công tăng thêm 10%.

#### Phân Hệ Đặc Vụ: `CP9Agent` (Kế thừa `Character`)
- **Thuộc tính (`protected`):** `int doriki` (chỉ số sức mạnh chiến đấu).
- **Hành vi đặc trưng:** Override `isCP9()` trả về `true`. Định dạng chuỗi `str()`:
  `CP9 [name=<name>, hp=<hp>, atk=<atk>, def=<def>, speed=<speed>, energy=<energy>, doriki=<doriki>]`
- **Quy tắc chung:** Khi hạ gục một thành viên băng Mũ Rơm, nếu không có mô tả riêng, mặc định `morale` giảm đi 5.

**Các lớp con tiêu biểu của `CP9Agent`:**
1. **`Lucci`**:
   - `attack`: Sát thương = `atk + doriki / 20`. Nếu mục tiêu có `hp < 50% maxHp`, sát thương tăng thêm 20%.
   - `specialSkill`: Tiêu hao `25` energy. Sát thương = `280% atk`, bỏ qua 50% phòng thủ của mục tiêu.

2. **`Kalifa`**:
   - `specialSkill`: Tiêu hao `18` energy. Sát thương = `140% atk`. Giảm `morale` của phe Mũ Rơm đi 8 đơn vị (giảm `12` nếu mục tiêu là `Nami`), đồng thời giảm tốc độ của mục tiêu đi 6 đơn vị.
3. **`Kumadori`**:
   - `specialSkill`: Tiêu hao `16` energy. Sát thương = `30 + doriki / 10`. Nếu `hp < 40% maxHp` của bản thân, sát thương được cộng thêm 25 đơn vị.
4. **`Fukurou`**:
   - `specialSkill`: Tiêu hao `14` energy. Sát thương = `130% atk`. Kỹ năng này sẽ nhắm vào nhân vật có lượng máu thấp nhất trong phe đối phương.
5. **`Jabra`**:
   - `attack`: Sát thương = `atk`.
   - `specialSkill`: Tiêu hao `18` energy. Sát thương = `150% atk`, nếu `hp < 30% maxHp`, sát thương tăng thêm 25%, nếu hạ gục mục tiêu `morale -= 5`.
6. **`Blueno`**:
   - `attack`: Sát thương = `atk`.
   - `specialSkill`: Tiêu hao `15` energy. Sát thương = `130% atk`, nếu `hp > 50% maxHp`, sát thương tăng thêm 20, nếu `hp <= 50% maxHp`, sát thương tăng thêm 40.  

---

###  2.2. Phân Cấp Công Trình (Building Hierarchy)

#### Lớp Cơ Sở Trừu Tượng: `Building`
- **Thuộc tính:**
  - `string name`: Tên công trình.
  - `int hp`, `int maxHP`: Độ bền hiện tại và tối đa.
  - `bool destroyed`: Trạng thái đã bị phá hủy hay chưa.
- **Phương thức chính:**
  - `Constructor(name, hp)`: Gán `maxHP = hp`. Nếu `hp > 0` gán `destroyed = false`, ngược lại `true`.
  - `virtual ~Building()`: Hàm hủy ảo.
  - `void receiveDamage(int damage)`: Trừ trực tiếp vào `hp`. Nếu `hp <= 0` thì `hp = 0` và `destroyed = true`.
  - `bool isDestroyed() const;`
  - `virtual void applyEffect(BattleContext& context) = 0;` (Gọi cuối lượt để áp dụng hiệu ứng).
  - `virtual void onDestroyed(BattleContext& context);` (Gọi ngay khi công trình vừa bị phá hủy để kích hoạt hiệu ứng một lần).
  - `virtual string str() const;` -> Trả về dạng chuỗi thông tin công trình.

#### Các Lớp Con Cụ Thể Của `Building`:
1. **`MainGate` (Cổng chính):**
   - `applyEffect`: Nếu chưa bị phá, **tiến độ giải cứu Robin không tăng** trong lượt này (chặn mọi nguồn tăng tiến độ).
   - `onDestroyed`: `context.mainGateDestroyed = true`, `rescueProgress += 20`, `morale += 5`.
2. **`Courthouse` (Tòa án):**
   - `applyEffect`: Nếu chưa bị phá, `alarmLevel += 5` sau mỗi lượt.
   - `onDestroyed`: `alarmLevel -= 20`, đồng thời cơ chế tự tăng 5 đơn vị mỗi lượt sẽ không còn hiệu lực.
3. **`TowerOfJustice` (Tháp công lý):**
   - `applyEffect`: Nếu `mainGateDestroyed == true` và Robin chưa được giải cứu (`robinRescued == false`), `rescueProgress += 5` sau mỗi lượt. Nếu `rescueProgress >= 100`, gán `robinRescued = true` và `morale += 10`.
4. **`BridgeOfHesitation` (Cầu do dự):**
   - `applyEffect`: Nếu `robinRescued == true`, cầu tự động mở (`bridgeOpened = true`) và `escapeProgress += 5` mỗi lượt.
5. **`BusterCallShip` (Tàu chiến Buster Call):**
   - `applyEffect`: Nếu chưa bị phá, `busterCallTimer -= 1` sau mỗi lượt. Nếu `busterCallTimer <= 0`, trận đánh lập tức kết thúc với kết quả `BUSTER_CALL`.
   - `onDestroyed`: Khi bị phá, `busterCallTimer += 3`.

---

###  2.3. Lớp Quản Lý Trạng Thái: `BattleContext`
Lưu trữ toàn bộ thông tin chiến trường toàn cục.
- **Các thuộc tính (`public`):**
  - `int turnCount`: Số lượt đã diễn ra.
  - `int morale`: Tinh thần phe Mũ Rơm `[0, 100]`.
  - `int alarmLevel`: Mức báo động `[0, 100]`.
  - `int rescueProgress`: Tiến độ giải cứu Robin `[0, 100]`.
  - `int escapeProgress`: Tiến độ rút lui `[0, 100]`.
  - `int busterCallTimer`: Thời gian đếm ngược Buster Call.
  - `bool mainGateDestroyed`, `bool robinRescued`, `bool bridgeOpened`, `bool battleEnded`.
  - `string resultCode`: Mã kết quả trận đấu.
- **Phương thức:**
  - Constructor khởi tạo toàn bộ giá trị mặc định.
  - `void nextTurn()`: Tăng `turnCount` thêm 1.

---

###  2.4. Lớp Điều Phối Trận Đấu: `EniesLobbyBattle`
Lớp trung tâm quản lý vòng lặp trận đấu.
- **Thuộc tính (`private`):**
  - `Character** strawHats`: Mảng động lưu tối đa 7 nhân vật Mũ Rơm.
  - `int strawHatCount`: Số lượng thực tế.
  - `Character** cp9Agents`: Mảng động lưu tối đa 7 đặc vụ CP9.
  - `int cp9Count`: Số lượng thực tế.
  - `Building** buildings`: Mảng động lưu tối đa 5 công trình.
  - `int buildingCount`: Số lượng thực tế.
  - `Node* turnOrder`: Danh sách liên kết đơn quản lý thứ tự hành động (mỗi Node chứa `Character* data` và `Node* next`).
  - `BattleContext context`: Đối tượng trạng thái trận đánh.
  - `int maxTurns`: Số lượt giới hạn tối đa của file đầu vào.

---

##  3. Quy Tắc Trận Chiến & Vòng Lặp Trò Chơi (Game Loop)

###  3.1. Quy Trình Xử Lý Một Lượt (Turn Processing)
Hàm `runBattle()` xử lý lặp lại các bước sau cho đến khi `context.battleEnded == true` hoặc `context.turnCount >= maxTurns`:
1. **Lấy nhân vật hành động:** Lấy node đầu tiên từ danh sách liên kết `turnOrder`.
2. **Kiểm tra trạng thái:** Nếu nhân vật đã bị hạ (`alive == false`), bỏ qua lượt, đưa node này xuống cuối danh sách `turnOrder` và chuyển sang lượt kế tiếp.
3. **Thực hiện hành động (Nếu còn sống):**
   - **Xác định mục tiêu:** Theo đúng Quy tắc chọn mục tiêu bên dưới.
   - **Lựa chọn kỹ năng:**
     - Nếu nhân vật đủ năng lượng, bắt buộc thi triển `specialSkill`.
     - Ngược lại, thực hiện đòn tấn công thường `attack`.
   - **Xử lý cuối lượt:** Gọi phương thức `endTurn(context)` của nhân vật đó.
4. **Đệ trình danh sách:** Đưa node nhân vật vừa hành động từ đầu danh sách xuống **cuối danh sách** `turnOrder`.
5. **Cập nhật công trình:** Gọi `processBuildings()` để lần lượt thực hiện `applyEffect(context)` của tất cả các công trình chưa bị hủy (theo đúng thứ tự nạp vào mảng).
6. **Tăng Turn:** Gọi `context.nextTurn()`.
7. **Kiểm tra điều kiện kết thúc:** Duyệt qua các điều kiện kết thúc để cập nhật `resultCode` và thiết lập `battleEnded = true`.

###  3.2. Quy Tắc Chọn Mục Tiêu (Target Selection Rules)

#### A. Đối với băng Mũ Rơm:
Khi đến lượt của một thành viên băng Mũ Rơm, mục tiêu được ưu tiên lựa chọn theo thứ tự ưu tiên sau:
1. **Ưu tiên tấn công Công trình chưa bị phá hủy:**
   - Nếu `MainGate` chưa bị phá $\\rightarrow$ Nhắm vào `MainGate`.
   - Nếu `MainGate` đã bị phá nhưng `Courthouse` chưa bị phá $\\rightarrow$ Nhắm vào `Courthouse`.
2. **Nếu hai công trình trên đã bị phá hủy:** Nhắm mục tiêu vào các đặc vụ CP9 còn sống.
   - *Quy tắc chọn đặc vụ:* Chọn đặc vụ có **lượng máu hiện tại thấp nhất**. Nếu có nhiều đặc vụ cùng lượng máu thấp nhất, chọn đặc vụ có **chỉ số phòng thủ cơ bản thấp nhất**.
3. *Ngoại lệ kỹ năng của Chopper:* `specialSkill` của Chopper không tuân theo quy tắc trên, nó luôn chọn thành viên phe Mũ Rơm đang có **lượng máu thấp nhất** để hồi phục.

#### B. Đối với lực lượng CP9:
Đặc vụ CP9 luôn nhắm mục tiêu tấn công vào các thành viên băng Mũ Rơm còn sống:
- *Quy tắc chọn:* Chọn thành viên phe Mũ Rơm có **chỉ số tốc độ (`speed`) cao nhất**. Nếu có nhiều nhân vật có cùng tốc độ cao nhất, chọn nhân vật có **lượng máu hiện tại thấp nhất**.

---

###  3.3. Điều Kiện Kết Thúc Trận Đánh & Kết Quả (`resultCode`)
Sau mỗi lượt, hệ thống kiểm tra các điều kiện theo thứ tự ưu tiên từ trên xuống dưới. Điều kiện nào thỏa mãn trước sẽ quyết định kết quả:

| Thứ tự | Điều kiện kiểm tra | Mã kết quả (`resultCode`) |
| :---: | :--- | :--- |
| **1** | `context.robinRescued == true` **VÀ** `context.escapeProgress >= 100` | `STRAW_HAT_WIN` |
| **2** | `context.busterCallTimer <= 0` | `BUSTER_CALL` |
| **3** | Toàn bộ thành viên trong mảng `strawHats` đã bị hạ (`alive == false`) | `CP9_WIN` |
| **4** | Toàn bộ đặc vụ trong mảng `cp9Agents` đã bị hạ (`alive == false`) | `STRAW_HAT_WIN_BY_DEFEAT_CP9` |
| **5** | `context.turnCount >= maxTurns` | `TIME_OUT` |

---

##  4. Quy Định Định Dạng Dữ Liệu Đầu Vào / Đầu Ra

###  4.1. Định Dạng File Cấu Hình Đầu Vào (`loadFromFile`)
File cấu hình chứa nhiều dòng không theo thứ tự cố định. Mỗi dòng phân tách bằng khoảng trắng với từ khóa đầu dòng:
- `CONTEXT <morale> <alarmLevel> <rescueProgress> <escapeProgress> <busterCallTimer> <maxTurns>`
- `STRAW_HAT <name> <hp> <atk> <def> <speed> <energy> <bounty>`
- `CP9 <name> <hp> <atk> <def> <speed> <energy> <doriki>`
- `BUILDING <name> <hp>`

*Lưu ý khi đọc file:* Khởi tạo đúng lớp con dựa trên giá trị tên (`name`). Ví dụ: nếu tên là "Luffy" thì `new Luffy(...)`, tên công trình là "MainGate" thì `new MainGate(...)`.

###  4.2. Định Dạng Đầu Ra Phương Thức `getResult()`
Khi trận đấu kết thúc, chuỗi trả về từ hàm `getResult()` phải tuân thủ nghiêm ngặt cấu trúc sau:  `resultCode turnCount morale alarmLevel rescueProgress escapeProgress busterCallTimer`