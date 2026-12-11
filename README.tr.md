[🇪🇸 Español](README.es.md) | [🇬🇧 English](README.md) | [🇹🇷 Türkçe](README.tr.md)

# Flood Tuber Mod ES - OBS Eklentisi

**Flood Tuber Mod ES**, yayınlarınıza hayat katan hafif ve güçlü tepkisel PNGTuber avatar eklentisi **Flood Tuber**'ın (orijinal yapımcı: *justflood*) geliştirilmiş ve özelleştirilmiş sürümüdür. Mikrofonunuzun ses seviyesini algılayarak avatarınızı konuşma, göz kırpma, boşta hareket ve sessizlikte rastgele oynatılan çoklu aksiyon animasyonlarıyla canlandırır.

## Bu Sürümdeki Yenilikler (`flood-tuber-mod-es`)

*   **🇪🇸 Tam İspanyolca Dil Desteği:** İspanyolca (`es-ES.ini`) çevirisi eklendi; İngilizce, Fransızca, Japonca, Türkçe ve Çince dil dosyaları güncellendi.
*   **💤 Boşta Hareket Efektleri (Idle Motion):** Avatar **konuşmuyorken** çalışacak bağımsız hareket efektlerini (`Zıplama`, `Titreme`, `Salınım` veya `Yok`), hızını ve gücünü ayarlayabilirsiniz.
*   **🎲 Çoklu Rastgele Aksiyon Yuvaları (1–10):** 1'den 10'a kadar dinamik boşta aksiyon yuvası açabilirsiniz. Avatar ayarlanan rastgele sessizlik süresi (örneğin 3–5 saniye) boyunca konuşmadığında, dolu yuvalardan birini rastgele seçip oynatır.
*   **🎞️ Numaralı Görsel Dizisi Desteği:** Hareketli **GIF**, **WebP** ve **APNG** dosyalarına ek olarak, aksiyon yuvaları ardışık numaralandırılmış görsel dizilerini (örneğin `anim_01.png`, `anim_02.png`...) otomatik algılar ve kare süresini milisaniye cinsinden ayarlamanıza olanak tanır.

## Özellikler

*   **🎙️ Sese Duyarlı:** Mikrofon girişine göre otomatik olarak "Bekleme" (Idle) ve "Konuşma" (Talking) modları arasında geçiş yapar.
*   **🖼️ 3-Kare Konuşma Animasyonu:** Daha akıcı ve doğal konuşma efektleri için `Talk A`, `Talk B` ve `Talk C` karelerini (ve göz kırpma varyasyonlarını) destekler.
*   **📚 Avatar Kütüphanesi:** Hazır avatar setlerini (görseller + ayarlar) tek tıkla veya kısayol tuşlarıyla yükleyip değiştirebileceğiniz dahili kütüphane sistemi.
*   **👀 Otomatik Göz Kırpma:** Avatarınıza canlılık katmak için ayarlanabilir aralıklarla göz kırpma animasyonu.
*   **🌊 Hareket Efektleri (Konuşma ve Boşta):**
    *   **Shake (Titreme):** Avatar titrer.
    *   **Bounce (Zıplama):** Avatar yukarı aşağı zıplar.
    *   **Oscillating (Salınım):** Avatar sinüs dalgası gibi hareket eder.
    *   **None (Yok):** Sabit durur.
*   **🎞️ Gelişmiş Animasyon Desteği:** **APNG**, **WebP**, **GIF** ve **Numaralı Görsel Dizileri** için tam destek.
    *   **Akıllı Algılama:** Dosya uzantısı yanlış olsa bile (.png olarak kaydedilmiş APNG gibi) animasyonları otomatik algılar.
*   **⚡ Konuşma Animasyon Hızı:** Avatarınızın konuşma hızını (ağız hareketlerini) özel bir kaydırıcı ile ayarlayın.
*   **↔️ Aynalama (Mirror):** Tek bir kutucuk ile avatarınızı yatay olarak çevirebilirsiniz.
*   **🛠️ Avatara Özel Ayarlar:** Kütüphanedeki her avatarın hassasiyet, hız, yuva sayısı ve zamanlama ayarlarını içeren kendi `settings.ini` dosyası olabilir.

## Kurulum

En güncel sürümü bu deponun Releases sayfasından indirebilirsiniz:

*   **[GitHub Releases (flood-tuber-mod-es)](https://github.com)**

> **📌 OBS Studio Sürüm Uyumluluğu:**
> *   **OBS Studio 33.0.0 ve üzeri:** **v1.2.0+** tabanlı sürümleri kullanın.

### Seçenek 1: Taşınabilir / Zip (Manuel - Windows)
1.  Releases sayfasından `.zip` dosyasını indirin.
2.  Arşiv içindeki `flood-tuber` klasörünü doğrudan `C:\ProgramData\obs-studio\plugins\` dizinine çıkarın (`C:\ProgramData\obs-studio\plugins\flood-tuber\bin\64bit\flood-tuber.dll` ve `C:\ProgramData\obs-studio\plugins\flood-tuber\data` oluşacak şekilde).
3.  *(Eski bir sürümden güncelliyorsanız)* Çakışmaları önlemek için eski `C:\Program Files\obs-studio\obs-plugins\64bit\flood-tuber.dll` dosyasını ve `C:\Program Files\obs-studio\data\obs-plugins\flood-tuber` klasörünü silin.
4.  OBS Studio'yu yeniden başlatın.

### Seçenek 2: Linux (Derleme ve Kurulum)
1. Gerekli bağımlılıkları yükleyin (Ubuntu/Debian örneği):
   ```bash
   sudo apt install build-essential cmake libobs-dev libwebp-dev
   ```
2. Eklentiyi derleyin:
   ```bash
   cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
   cmake --build build -j\$(nproc)
   ```
3. OBS eklenti dizininize kurun:
   * **Yerel / Sistem OBS:**
     ```bash
     mkdir -p ~/.config/obs-studio/plugins/flood-tuber/bin/64bit
     mkdir -p ~/.config/obs-studio/plugins/flood-tuber/data
     cp build/flood-tuber.so ~/.config/obs-studio/plugins/flood-tuber/bin/64bit/
     cp -r data/* ~/.config/obs-studio/plugins/flood-tuber/data/
     ```
   * **Flatpak OBS:**
     ```bash
     mkdir -p ~/.var/app/com.obsproject.Studio/config/obs-studio/plugins/flood-tuber/bin/64bit
     mkdir -p ~/.var/app/com.obsproject.Studio/config/obs-studio/plugins/flood-tuber/data
     cp build/flood-tuber.so ~/.var/app/com.obsproject.Studio/config/obs-studio/plugins/flood-tuber/bin/64bit/
     cp -r data/* ~/.var/app/com.obsproject.Studio/config/obs-studio/plugins/flood-tuber/data/
     ```
4. OBS Studio'yu yeniden başlatın.

## Kullanım

1.  Sahnenize yeni bir **"Flood Tuber Avatarı"** (`Flood Tuber Avatar`) kaynağı ekleyin.
2.  **Ses Kaynağını Seçin:** Özellikler listesinden mikrofonunuzu seçin.
3.  **Avatar Yükleyin:**
    *   "Avatar Kütüphanesi" altından bir hazır ayar seçin ve **"Avatarı Yükle & Uygula"** butonuna basın.
    *   Veya Boşta, Konuşma, Göz Kırpma ve Boşta Aksiyon yuvaları için görsellerinizi manuel seçin.
4.  **Özelleştirin:**
    *   **Aktivasyon Eşiği** ayarını ses seviyenize göre düzenleyin.
    *   **Boşta Aksiyon Yuvaları (1–10)** sayısını ve Min/Max sessizlik bekleme sürelerini belirleyin.
    *   **Konuşma Hareketi** ve **Boşta Hareket** efektlerini seçin.

## Kendi Avatarınızı Oluşturma

### 🛠️ Kolay Yol: Flood Tuber Paket Oluşturucu (Web Aracı)
Topluluk geliştiricisi **Mardios Lambda** ([@Poste2Travail](https://github.com)) tarafından hazırlanan tarayıcı tabanlı aracı kullanabilirsiniz:

👉 **[Flood Tuber Paket Oluşturucu'yu Aç](https://github.io)** | [GitHub Deposu](https://github.com)

---

### 📁 Manuel Kurulum: Katı Dosya İsimlendirme Rehberi

> **⚠️ ÖNEMLİ: KESİN DOSYA İSİMLENDİRMESİ**
> Kütüphane klasöründen avatar yüklerken eklenti klasör içinde tam olarak aşağıdaki dosya adlarını arar:

1.  Özelliklerdeki **"Avatar Klasörünü Aç"** butonuna tıklayın.
2.  Avatarınızın ismiyle yeni bir klasör oluşturun (örn: `Benim Avatarim`).
3.  Görsellerinizi içine atın ve şu şekilde adlandırın:
    *   `idle.png` *(zorunlu)*
    *   `talk_a.png`, `talk_b.png`, `talk_c.png`
    *   `blink.png`
    *   `action.png` *(Yuva 1)* ve `action_2.png` – `action_10.png` *(ek yuvalar)*
    *   *(İsteğe bağlı)* Konuşurken göz kırpmak için `talk_a_blink.png`, `talk_b_blink.png`, `talk_c_blink.png`.
4.  OBS'de **"Avatar Listesini Yenile"** butonuna basın, yeni klasörünüzü seçin ve **"Avatarı Yükle & Uygula"** butonuna tıklayın.

## Katkıda Bulunanlar ve Lisans

*   **Orijinal Yapımcı:** [justflood](https://github.com)
*   **Geliştirilmiş Sürüm (`flood-tuber-mod-es`):** [twistedwolfyt00](https://github.com/twistedwolfyt00/flood-tuber-mod-es)

Bu proje GNU General Public License v2.0 (GPLv2) Lisansı altında lisanslanmıştır.
