# Minitalk - UNIX Signal Communication

42 School Minitalk projesi - UNIX sinyalleri kullanarak süreçler arası iletişim.

## 📖 Açıklama

Minitalk, UNIX sinyallerini (SIGUSR1 ve SIGUSR2) kullanarak client ve server arasında metin mesajları göndermeyi sağlayan bir iletişim programıdır.

## 🚀 Özellikler

- SIGUSR1 ve SIGUSR2 sinyalleri ile bit bazlı iletişim
- Server onay mekanizması (acknowledgement)
- Unicode karakter desteği
- Güvenilir sinyal iletimi

## 🛠️ Derleme

```bash
make
```

Bu komut `server` ve `client` çalıştırılabilir dosyalarını oluşturur.

## 📋 Kullanım

### 1. Server'ı Başlat
```bash
./server
```
Server başladığında PID'sini ekrana yazdırır.

### 2. Client ile Mesaj Gönder
```bash
./client <SERVER_PID> "mesajınız"
```

### Örnek
```bash
# Terminal 1
./server
# Çıktı: Server PID: 12345

# Terminal 2
./client 12345 "Merhaba 42!"
```

## 📁 Dosya Yapısı

```
42_Minitalk/
├── Makefile
├── server.c    # Server programı
└── client.c    # Client programı
```

## 🔧 Nasıl Çalışır?

1. **Client**: Her karakteri 8 bite dönüştürür
2. **Bit Gönderimi**: 
   - `0` biti için SIGUSR1
   - `1` biti için SIGUSR2
3. **Server**: Bitleri birleştirerek karakteri oluşturur
4. **Onay**: Server her bit için client'a SIGUSR1 gönderir
5. **Mesaj Sonu**: NULL karakter mesajın bittiğini belirtir

## 👤 Yazar

- **burozdem** - 42 Kocaeli

## 📄 Lisans

Bu proje 42 School eğitim programı kapsamında geliştirilmiştir.
