ErensiOS v0.1.0 — ESP32 Wireless Security Lab
Pasif Wi-Fi/BLE/BT-Classic tarama ve kanal analizi yapan, Android telefon + OTG kablo ile tamamen bilgisayarsız derlenip yüklenebilen bir ESP32 firmware'i.
Kapsam dışı bırakılanlar (bilinçli olarak)
Bu proje yalnızca kendi cihazlarınızda ve açıkça izin verilen test ortamlarında kullanılacak pasif gözlem/analiz araçları içerir:
Deauth / zorla bağlantı kesme saldırıları
Sahte erişim noktası (evil twin) ile parola/kimlik bilgisi toplama
BLE/BT reklam paketi spam veya flood
Bu üç özellik, "izinli ortam" ifadesiyle istense bile, kod düzeyinde başka cihaz veya ağları hedef alan saldırı araçlarına dönüştüğü için eklenmedi. Geriye kalan her şey — tarama, dinleme, kanal/sinyal analizi, kendi AP'nizin durumu — gerçek bir "wireless lab" paneli için zaten yeterli ve tamamen pasif/zararsızdır.
ÖNEMLİ — Derleme hakkında dürüst bir not
Bu kod bulut ortamında yazıldı; burada gerçek bir ESP32 toolchain (arduino-cli
esp32 board paketi) ve internet erişimi olmadığı için gerçek bir derleme testi yapamadım. Kod, ESP32 Arduino core'un standart API'lerine göre satır satır gözden geçirilerek yazıldı, ancak ilk derlemede şu noktalarda küçük uyarlamalar gerekebilir (esp32 board paketi sürümüne göre değişebilen API'ler):
BLEAdvertisedDeviceCallbacks::onResult imzası — bazı esp32 core sürümlerinde parametre BLEAdvertisedDevice advertisedDevice (değer), bazılarında BLEAdvertisedDevice* advertisedDevice (işaretçi) olabilir. Derleyici "does not override" hatası verirse, BLEScanner.h ve BLEScanner.cpp içindeki onResult imzasını işaretçi/referans olarak güncellemeniz yeterlidir.
BTAdvertisedDevice / discoverAsync — BluetoothSerial.h API'si de esp32 core sürümüne göre küçük farklar gösterebilir.
Eğer derlerken hata alırsanız, hatayı olduğu gibi paylaşın; satır satır düzeltirim. "Yarım kod" bırakmadım — amaç baştan itibaren eksiksiz ve okunabilir bir temel sunmaktı, ama gerçek donanım + gerçek derleyici olmadan %100 garanti veremem.
1. Dosya yapısı
ErensiOS/
├── Firmware/
│   └── ErensiOS/              <- Arduino IDE'de AÇACAĞINIZ klasör (sketch)
│       ├── ErensiOS.ino
│       ├── WiFiScanner.h / .cpp
│       ├── BLEScanner.h / .cpp
│       └── WebContent.h        (HTML/CSS/JS flash'a gömülü hali)
├── Modules/
│   ├── WiFi/WiFiScanner.h,.cpp        <- okunabilir kaynak kopyası
│   └── Bluetooth/BLEScanner.h,.cpp    <- okunabilir kaynak kopyası
├── WebPanel/
│   ├── index.html
│   ├── style.css
│   └── app.js
└── Logs/
Neden iki kopya var? Arduino IDE / arduino-cli, bir sketch'in TÜM kaynak dosyalarının .ino ile aynı klasörde olmasını zorunlu kılar; alt klasörlerdeki .h/.cpp dosyalarını otomatik görmez. Bu yüzden:
Modules/ → istediğiniz dosya yapısına uygun, okunabilir/düzenlenebilir kaynak kopyası.
Firmware/ErensiOS/ → gerçekten derleyeceğiniz klasör; aynı dosyaların birebir kopyasını içerir.
Bir modülde değişiklik yaparsanız, hem Modules/ hem Firmware/ErensiOS/ içindeki dosyayı güncellemeyi unutmayın (ya da sadece Firmware/ErensiOS/ içinde çalışıp orayı esas alın).
WebPanel/ klasöründeki index.html, style.css, app.js — panelin okunabilir kaynağı. Bunlar ayrıca WebContent.h içine PROGMEM (flash) string'leri olarak gömülüdür, böylece SPIFFS/LittleFS yükleme adımına gerek kalmaz; sadece .ino'yu derleyip yüklemeniz yeterlidir.
Logs/ klasörü şu an boş; ileride seri/sistem loglarını dosyaya yazan bir modül eklenirse buraya örnek çıktı konulabilir.
2. Gereksinimler
Android telefon (USB-C, OTG destekli)
USB-C OTG kablosu/adaptörü
ESP32-WROOM-32 Dev Board + USB kablosu (telefon → ESP32)
Termux (F-Droid'den, Play Store sürümü güncel değil) VEYA Arduino IDE'nin Android portu / "ArduinoDroid" gibi bir uygulama
Bu rehber, en esnek ve güncel yöntem olan Termux + arduino-cli yolunu anlatır.
3. Android OTG ile kurulum adımları (Termux + arduino-cli)
Termux'u kurun (F-Droid üzerinden, Play Store sürümü yıllardır güncellenmiyor).
Paketleri kurun:
pkg update && pkg upgrade
pkg install arduino-cli git
ESP32 board paketini ekleyin:
arduino-cli config init
arduino-cli config set board_manager.additional_urls \
  https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
arduino-cli core update-index
arduino-cli core install esp32:esp32
Proje dosyalarını telefona alın — bu zip'i indirip Termux'un erişebileceği bir klasöre (örn. ~/storage/downloads/ sonrası termux-setup-storage ile) çıkarın, ya da doğrudan:
termux-setup-storage
cd ~/storage/downloads
unzip ErensiOS.zip
cd ErensiOS/Firmware/ErensiOS
Derleyin:
arduino-cli compile --fqbn esp32:esp32:esp32 .
(esp32:esp32:esp32 = "ESP32 Dev Module" kart profili)
ESP32'yi OTG ile bağlayın, telefon USB cihaz izni isteyecektir, izin verin. Bağlı portu bulun:
arduino-cli board list
Genelde /dev/ttyUSB0 veya /dev/ttyACM0 olarak görünür. Termux'ta doğrudan seri port erişimi kısıtlı olabilir; bu durumda arduino-cli yükleme adımı yerine esptool.py ile, Termux:API veya kök (root) gerektirmeyen bir USB-seri köprü uygulaması (örn. "Serial USB Terminal" ya da arduino-cli'nin Android için derlenmiş sürümü) üzerinden port erişimi sağlamanız gerekebilir. Bu, telefon modeline ve Android USB izin modeline göre değişir.
Yükleyin:
arduino-cli upload -p /dev/ttyUSB0 --fqbn esp32:esp32:esp32 .
ESP32 yeniden başlar, ErensiOS adlı Wi-Fi ağını yayınlamaya başlar.
Alternatif: ArduinoDroid / Arduino IDE (Android)
Eğer komut satırı yerine grafik arayüz tercih ederseniz, bu .ino + .h/.cpp dosyalarını "ArduinoDroid" uygulamasında aynı sketch klasörüne kopyalayıp kart olarak "ESP32 Dev Module" seçip derleyebilirsiniz. Adımlar uygulamaya göre değişir; temel mantık aynıdır (board paketi kurulumu + sketch açma + derle + yükle).
4. Web paneline bağlanma
ESP32 açıldıktan sonra telefonunuzun Wi-Fi ayarlarından ErensiOS ağına bağlanın.
Parola: erensiadmin
Herhangi bir tarayıcıda şu adresi açın:
http://192.168.4.1
Panelde dört sekme görürsünüz: Durum, Wi-Fi, Bluetooth, Sistem.
5. Hata ve bellek kontrolü (kod incelemesi)
Yapılan statik inceleme ve tasarım kontrolleri:
Kontrol
Durum
loop() içinde uzun delay()
Yok — yalnızca setup() içinde AP'nin ayağa kalkması için tek seferlik 100ms
Wi-Fi taraması web sunucusunu kilitliyor mu
Hayır — WiFi.scanNetworks(async=true) + durum kontrolü (scanComplete())
BLE taraması web sunucusunu kilitliyor mu
Hayır — ayrı FreeRTOS görevi (Core 0), web sunucusu Core 1'de
Dinamik String kullanımı (heap parçalanması riski)
Tarama sonuçları char[] sabit dizilerde tutulur; String yalnızca kısa ömürlü JSON oluşturmada kullanılır
Harici kütüphane bağımlılığı
Yok — yalnızca ESP32 Arduino core ile GELEN kütüphaneler (WiFi.h, WebServer.h, BLEDevice.h, BluetoothSerial.h)
Bellek sızıntısı riski (BLE tarama sonuçları)
Her tarama turundan sonra clearResults() ile dahili tampon temizlenir; kendi listemiz sabit boyutlu (30 cihaz)
Eşzamanlılık güvenliği (BLE görevi ↔ web handler)
SemaphoreHandle_t mutex ile korunur
Flash kullanımı
Web paneli (~17 KB ham HTML/CSS/JS) PROGMEM'de; 4 MB flash için önemsiz
Bilinmeyen/doğrulanamayan tek nokta: Gerçek donanımda derleme ve RAM/flash kullanım yüzdesi (arduino-cli compile çıktısındaki "Sketch uses X bytes" satırı) — bunu yalnızca siz, gerçek derleyiciyle görebilirsiniz. Yukarıdaki "Derleme hakkında dürüst bir not" bölümünde belirtilen 1-2 API uyarlaması dışında ciddi bir sorun beklemiyorum, ama bunu söylemek gerçek derlemenin yerini tutmaz.
6. Sürüm yol haritası (v0.1.0 sonrası)
v0.1.0 = derlenebilir temel sürüm (bu teslimat). Sonraki adımlar için öneriler:
Wi-Fi/BLE tarama sonuçlarını Logs/ altına CSV olarak kaydetme (NVS veya LittleFS ile, dikkatli flash aşınması yönetimiyle)
AP parolasını panel üzerinden değiştirme arayüzü
Kendi AP'nizin güvenlik yapılandırmasını (WPA2 şifreleme gücü, açık ağ uyarısı vb.) değerlendiren basit bir "öz-denetim" sekmesi
BLE cihazları için üretici (manufacturer data) alanının ayrıştırılması
