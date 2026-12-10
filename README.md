\# Labirent Oyun Motoru



C++ ve SFML kullanılarak geliştirilmiş; rastgele labirent üretimi, yol bulma algoritmalarının görselleştirilmesi ve çalışma sürelerinin veri yapıları/sıralama algoritmaları ile analiz edilmesini sağlayan bir uygulamadır\[cite: 44, 45, 49, 53].



\## Özellikler ve Algoritmalar

\* \*\*Labirent Üretimi:\*\* Ayrık kümeler (`Union-Find`) ve kenar karıştırma yaklaşımıyla başlangıçtan bitişe geçilebilir labirent oluşturma.

\* \*\*Yol Bulma Algoritmaları:\*\* Adım adım görselleştirme ve en kısa/bulunan yolun çizimi ile birlikte \*\*DFS\*\*, \*\*BFS\*\* ve \*\*A\\\*\*\* (Manhattan sezgisel fonksiyonu ile) algoritmaları\[cite: 44, 45, 49].

\* \*\*Performans Kaydı ve Analiz:\*\* Çözüm sürelerinin (mikrosaniye cinsinden) \*\*AVL Ağacı\*\* üzerinde saklanıp sıralı yazdırılması, \*\*MergeSort\*\* ve \*\*QuickSort\*\* ile sıralanması, \*\*Binary Search\*\* ile arama yapılması ve sonuçların `sonuclar.csv` dosyasına aktarılması\[cite: 49].

\* \*\*Arayüz:\*\* SFML tabanlı pencere, butonlar (`DFS Coz`, `BFS Coz`, `A\* Coz`, `Temizle`, `Analiz \& CSV Rapor`) ve anlık süre göstergesi\[cite: 49].



\## Proje Yapısı

\* `main.cpp`: Ana uygulama döngüsü, arayüz butonları, labirent üretimi, AVL ağacı, sıralama/arama ve CSV kayıt işlemleri\[cite: 49].

\* `BFS.h`, `DFS.h`, `AStar.h`: Yol bulma algoritmalarının şablon (`template`) tabanlı implementasyonları\[cite: 44, 45, 49].

\* `Settings.h`: Grid boyutu ve hücre ölçüsü gibi temel ayar sabitleri\[cite: 51].

\* `LabirentProjesi.dev`: Embarcadero Dev-C++ proje dosyası\[cite: 47, 52].

\* `src/fonts/Quantico-Bold.ttf`: Arayüz metinleri için kullanılan yazı tipi\[cite: 49, 54].



\## Gereksinimler ve Çalıştırma

1\. Sisteminde \*\*SFML\*\* kütüphanesinin ve uyumlu bir C++ derleyicisinin (örneğin MinGW / Dev-C++) kurulu olduğundan emin ol\[cite: 47, 52].

2\. `LabirentProjesi.dev` dosyasını Dev-C++ ile aç veya kaynak dosyaları SFML kütüphaneleri (`sfml-graphics`, `sfml-window`, `sfml-system`) ile derle\[cite: 47, 52].

3\. Çalıştırılabilir dosyanın bulunduğu çalışma dizininden `src/fonts/Quantico-Bold.ttf` yoluna erişilebildiğinden emin olarak programı başlat\[cite: 49, 54].

