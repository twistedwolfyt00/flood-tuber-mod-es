[🇪🇸 Español](README.es.md) | [🇬🇧 English](README.md) | [🇹🇷 Türkçe](README.tr.md)

# Flood Tuber Mod ES - OBS Eklentisi (justflood tarafından geliştirilen Flood Tuber'dan çatallanmıştır)

**Flood Tuber Mod ES**, orijinal olarak **justflood** tarafından oluşturulan yerel OBS Studio eklentisi **[Flood Tuber](https://github.com/justflood/flood-tuber)**'ın ücretsiz, değiştirilmiş ve geliştirilmiş bir çatalıdır (fork).

* **Bu modun amacı:** Orijinal eklentinin hafifliğini korurken tam İspanyolca yerelleştirme, güncellenmiş çoklu dil desteği ve yeni boşta durma animasyonu mekanikleri (sessizken boşta hareket ve çoklu yuva rastgele boşta eylemler) eklemek.
* **Mevcut sürüm:** **v1.3.1** (**Flood Tuber v1.3.0+** üzerine inşa edilmiştir; OBS Studio 33.0.0 ve üzeri sürümlerle ve kaynak kodundan derlendiğinde daha eski sürümlerle uyumludur).
* **Orijinal projeyi destekleyin:** Resmi standart sürümü arıyorsanız veya orijinal geliştiriciyi doğrudan desteklemek istiyorsanız resmi **[justflood/flood-tuber](https://github.com/justflood/flood-tuber)** deposunu ziyaret edip yıldız vermenizi öneririz.
* **Şeffaflık ve Güvenlik (%100 Açık Kaynak):** Bu eklenti virüs, izleyici veya kötü amaçlı kod içermez. Değiştirilen tüm kaynak kodları, herhangi bir kullanıcının veya geliştiricinin inceleyebilmesi ve kendisinin derleyebilmesi için **GNU GPLv2** lisansı altında bu depoda açıkça yayınlanmıştır. *(Not: Ücretli bir ticari dijital sertifikası olmayan bir topluluk projesi olduğundan, ilk çalıştırdığınızda Windows SmartScreen "Bilinmeyen Yayımcı" uyarısı gösterebilir; bu açık kaynaklı yazılımlar için tamamen normaldir).*

---

## Bu Çataltaki Yenilikler (`flood-tuber-mod-es`)

* **🇪🇸 Tam İspanyolca Yerelleştirme ve Çoklu Dil Desteği:** Arayüz ve ipuçları tamamen İspanyolcaya (`es-ES.ini`) çevrildi; ayrıca İngilizce (`en-US.ini`), Fransızca (`fr-FR.ini`), Japonca (`ja-JP.ini`), Türkçe (`tr-TR.ini`) ve Çince (`zh-CN.ini`) dillerinde güncellemeler yapıldı.
* **💤 Boşta Hareket Efektleri (Idle Motion):** Avatar **konuşmuyorken** ayarlanabilir hız (%) ve güç (px) ile bağımsız görsel efektler (`Zıplama`, `Titreme`, `Salınım` veya `Yok`) yapılandırın.
* **🎲 Çoklu Yuva Rastgele Boşta Eylemler (1 ila 10):** 1'den 10'a kadar dinamik olarak boşta eylem yuvası açın. Yapılandırılabilir rastgele bir süre (örneğin 3 ila 5 saniye) sessiz kaldıktan sonra avatar yüklü yuvalardan birini rastgele seçer ve oynatır.
* **🎞️ Numaralandırılmış Görüntü Dizisi Desteği:** Hareketli dosyalara (**GIF**, **WebP** ve **APNG**) ek olarak her eylem yuvası, milisaniye cinsinden ayarlanabilir kare zamanlaması ve otomatik tam döngü süresi hesaplamasıyla ardışık görüntü listeleri veya klasörleri (örneğin `anim_01.png`, `anim_02.png`...) yüklemenize olanak tanır.
* **ℹ️ Yerleşik "Hakkında" Paneli:** OBS'deki eklenti özelliklerinden orijinal `justflood` deposuna, bu depoya ve proje destek sayfasına doğrudan erişim.

---

## Özellikler

* **🎙️ Sese Duyarlı:** Mikrofonunuz için yapılandırılan ses eşiğine (dB) ve bırakma gecikmesine göre Boşta ve Konuşma durumları arasında otomatik geçiş yapar.
* **🖼️ 3 Kareli Konuşma Animasyonu + Göz Kırpma:** Doğal dudak senkronizasyonu için `Talk A`, `Talk B` ve `Talk C` karelerinin yanı sıra özel kapalı göz varyantlarını (`talk_a_blink.png` vb.) destekler.
* **📚 Avatar Kütüphanesi ve Kısayol Tuşları:** Tek tıkla veya OBS kısayol tuşlarıyla **10 adede kadar hızlı avatar yuvasını** (görüntüler + `settings.ini` yapılandırması) kaydedin, yükleyin ve aralarında geçiş yapın.
* **👀 Otomatik Göz Kırpma (Auto-Blink):** Yapılandırılabilir rastgele min/maks aralıklar ve ayarlanabilir süre.
* **🌊 Bağımsız Hareket Efektleri (Konuşma ve Boşta):**
  * **Titreme (Shake):** Dinamik titreşim.
  * **Zıplama (Bounce):** Yumuşak dikey zıplama.
  * **Salınım (Oscillating):** Akıcı sinüs dalgası hareketi.
  * **Yok (None):** Sabit avatar.
* **🎞️ Akıllı Format Algılama:** Dosya uzantısı yanlış adlandırılmış olsa bile gerçek animasyonları algılayarak **PNG**, **APNG**, **WebP**, **GIF**, **JPG**, **BMP**, **TGA** ve **Görüntü Dizilerini** destekler.
* **📐 Boyut Normalleştirme ve Ayna Modu:** Avatarlar arasında geçiş yaparken tümünün ekranda aynı boyutta kalması için ortak bir referans yüksekliği belirlemenize ve tek bir onay kutusuyla yatay olarak çevirmenize olanak tanır.

---

## Kurulum

En son sürümü (**v1.3.1**) bu deponun **[GitHub Releases](https://github.com/twistedwolfyt00/flood-tuber-mod-es

)** sayfasından indirin.

* **OBS Studio 33.0.0 ve üzeri:** **Flood Tuber Mod ES**'nin en son sürümünü (`v1.3.1`) kullanın.
* **OBS Studio 32.x ve öncesi:** Kaynak kodundan manuel olarak derleyin.

### Windows Yükleyici (Önerilen)
1. Releases sayfasından `flood-tuber-mod-es` `.exe` yükleyicisini indirin.
2. Dosyayı çalıştırın (Windows SmartScreen görünürse **Ek Bilgi** -> **Yine de Çalıştır** seçeneğine tıklayın).
3. Kurulum sihirbazını tamamlayın; eklentiyi `C:\ProgramData\obs-studio\plugins\flood-tuber-mod-es` dizinine kurar ve eski klasörleri temizler.

### Windows Taşınabilir (Portable)
1. Releases sayfasından `.zip` arşivini indirin.
2. `flood-tuber-mod-es` klasörünü `C:\ProgramData\obs-studio\plugins\` içine çıkarın.
3. Çakışmaları önlemek için `ProgramData` veya `Program Files\obs-studio` içindeki eski `flood-tuber` klasörlerini veya `.dll` dosyalarını silin ve OBS'yi yeniden başlatın.

### Linux Derleme
1. Derleme araçlarını yükleyin (`build-essential`, `cmake`, `libobs-dev`, `libwebp-dev`).
2. CMake ile derleyin (`cmake -B build -S . -DCMAKE_BUILD_TYPE=Release && cmake --build build`).
3. Derlenen `.so` ikili dosyasını ve `data` klasörünü `~/.config/obs-studio/plugins/flood-tuber-mod-es/` (veya Flatpak eşdeğeri) dizinine taşıyın ve OBS'yi yeniden başlatın.

---

## OBS'de Hızlı Kullanım

1. Sahnenize yeni bir **Flood Tuber Avatar** kaynağı ekleyin.
2. **Ses Kaynağı (Audio Source)** altından mikrofonunuzu seçin ve **Etkinleştirme Eşiğini (dB)** ayarlayın.
3. **Avatar Kütüphanesi**'nden bir ön ayar seçip **Avatarı Yükle ve Uygula**'ya tıklayın veya sprite'larınızı manuel olarak atayın (`idle.png` zorunludur).
4. **Konuşma Hareketi**, **Boşta Hareket**, **Ayna Modu** ve **Boşta Eylem Yuvalarını (1–10)** yapılandırın.

---

## Kendi Avatarlarınızı Oluşturma

* **Web Aracı (Package Builder):** Sprite'ları hizalamak ve kullanıma hazır bir `.zip` dışa aktarmak için Mardios Lambda'nın [Package Builder](https://github.com/Poste2Travail) ([GitHub](https://github.com/Poste2Travail)) aracını kullanın.
* **Manuel Kurulum:** `C:\ProgramData\obs-studio\plugins\flood-tuber-mod-es\data\avatars` dizinini açın, karakteriniz için bir klasör oluşturun ve dosyalarınızı tam adlarıyla yerleştirin: `idle.png` (zorunlu), `talk_a.png`, `talk_b.png`, `talk_c.png`, `blink.png`, `action.png` (`action_10.png`'ye kadar veya numaralandırılmış diziler) ve isteğe bağlı `talk_*_blink.png` kareleri. OBS'de **Avatar Kütüphanesi**'nden yeniden yükleyin.

---

## Projeyi Destekleyin (Bağışlar)

Bu eklenti tamamen ücretsiz ve açık kaynaklıdır. Bu geliştirmeleri faydalı buluyorsanız ve sürekli gelişimi desteklemek istiyorsanız:

[![StreamElements ile Bağış Yap](https://img.shields.io/badge/StreamElements-Ba%C4%9F%C4%B1%C5%9F%20Yap-0077FF?style=for-the-badge&logo=streamelements&logoColor=white)](https://streamelements.com/twistedwolfyt00-f4f00/tip)

## Emeği Geçenler ve Lisans

* **Orijinal Yazar:** justflood — [Flood Tuber](https://github.com/justflood/flood-tuber)
* **Modifikasyon:** twistedwolfyt00 — [Flood Tuber Mod ES](https://github.com/twistedwolfyt00/flood-tuber-mod-es)

Türev çalışma **GNU General Public License v2.0 (GPLv2)** lisansı altında dağıtılmaktadır. Ayrıntılar için `LICENSE` dosyasına bakın.
