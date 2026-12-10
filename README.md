\# Labirent Oyun Motoru



C++ ve SFML kullanılarak geliştirilmiş; rastgele labirent üretimi, yol bulma algoritmalarının görselleştirilmesi ve çalışma sürelerinin veri yapıları/sıralama algoritmaları ile analiz edilmesini sağlayan bir uygulamadır.



\## Özellikler ve Algoritmalar

\* \*\*Labirent Üretimi:\*\* Ayrık kümeler (`Union-Find`) ve kenar karıştırma yaklaşımıyla başlangıçtan bitişe geçilebilir labirent oluşturma.

\* \*\*Yol Bulma Algoritmaları:\*\* Adım adım görselleştirme ve en kısa/bulunan yolun çizimi ile birlikte \*\*DFS\*\*, \*\*BFS\*\* ve \*\*A\\\*\*\* (Manhattan sezgisel fonksiyonu ile) algoritmaları.

\* \*\*Performans Kaydı ve Analiz:\*\* Çözüm sürelerinin (mikrosaniye cinsinden) \*\*AVL Ağacı\*\* üzerinde saklanıp sıralı yazdırılması, \*\*MergeSort\*\* ve \*\*QuickSort\*\* ile sıralanması, \*\*Binary Search\*\* ile arama yapılması ve sonuçların `sonuclar.csv` dosyasına aktarılması.

\* \*\*Arayüz:\*\* SFML tabanlı pencere, butonlar (`DFS Coz`, `BFS Coz`, `A\* Coz`, `Temizle`, `Analiz \& CSV Rapor`) ve anlık süre göstergesi.



\## Proje Yapısı

\* `main.cpp`: Ana uygulama döngüsü, arayüz butonları, labirent üretimi, AVL ağacı, sıralama/arama ve CSV kayıt işlemleri.

\* `BFS.h`, `DFS.h`, `AStar.h`: Yol bulma algoritmalarının şablon (`template`) tabanlı implementasyonları.

\* `Settings.h`: Grid boyutu ve hücre ölçüsü gibi temel ayar sabitleri.

\* `LabirentProjesi.dev`: Embarcadero Dev-C++ proje dosyası.

\* `src/fonts/Quantico-Bold.ttf`: Arayüz metinleri için kullanılan yazı tipi.



\## Gereksinimler ve Çalıştırma

1\. Sisteminde \*\*SFML\*\* kütüphanesinin ve uyumlu bir C++ derleyicisinin kurulu olduğundan emin ol.

2\. Çalıştırılabilir dosyanın bulunduğu çalışma dizininden `src/fonts/Quantico-Bold.ttf` yoluna erişilebildiğinden emin olarak programı başlat
