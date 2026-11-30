## Temat projektu: 3 - Muzeum
### Autor: Michał Jurzec 
### Repozytorium GitHub: [https://github.com/Michaleqqq/projekt-muzeum]

## Opis

Projekt dotyczy symulacji funkcjonowania muzeum na podstawie określonych reguł organizacyjnych, finansowych, bezpieczeństwa oraz sygnałów wydawanych przez dyrektora, wraz z zapisywaniem raportów z przebiegu symulacji (logów) w pliku lub plikach tekstowych.

---

## Główne elementy i role w systemie

### Dyrektor muzeum
* Wydaje polecenia w postaci trzech sygnałów:
  * **sygnał1** – wstrzymanie wpuszczania zwiedzających do muzeum przez pracowników na stanowiskach kontroli bezpieczeństwa;
  * **sygnał2** – wznowienie wpuszczania zwiedzających przez pracowników na stanowiskach kontroli bezpieczeństwa;
  * **sygnał3** – opuszczenie muzeum przez wszystkich zwiedzających.

### Kasjer (kasa `K`)
* Obsługuje wejście do muzeum po opłaceniu biletu wstępu (z uwzględnieniem biletów standardowych: `22 PLN` dla obywateli i mieszkańców EOG oraz `32 PLN` dla osób spoza EOG).
* Obsługuje osoby z darmowym wstępem (dzieci i młodzież do `18. roku życia` oraz młodzież do `26. roku życia` będąca obywatelami lub rezydentami UE/EOG, a także darmowe wieczory w pierwszy piątek miesiąca od `18:00` do `21:45` z wyjątkiem lipca i sierpnia), wymagające wcześniejszej rezerwacji darmowego biletu online na konkretną godzinę / konkretny slot.
* Uwzględnia osoby, które zarezerwowały online darmowy bilet (ok. `1%`).
* Kontroluje i zapisuje liczbę sprzedanych oraz zarezerwowanych biletów w danym dniu.
* Komunikuje się na bieżąco z kontrolą bezpieczeństwa w celu ustalenia liczby osób, które weszły do muzeum (limit przebywających w muzeum w danym momencie wynosi co najwyżej `N` osób).
* Może zwrócić pieniądze osobom, które nie weszły do muzeum wyłącznie z uwagi na zbyt duży wymiar bagażu i mają zakupiony bilet, pod warunkiem ponownego zgłoszenia się do kasy i zwrotu biletu – zwrócony bilet może być następnie sprzedany innym zwiedzającym.

### Pracownik techniczny
* W momencie, gdy wszyscy zwiedzający opuścili muzeum po wydaniu przez dyrektora polecenia **sygnał3**, wysyła informację do dyrektora.

### Zwiedzający
* Pojawiają się w losowych momentach czasu w różnym wieku (od `1 roku` do `100 lat`).
* Dzieci poniżej `10. roku życia` wchodzą do muzeum pod opieką osoby dorosłej.
* Posiadają lub rezerwują bilety zgodnie z zasadami oraz podchodzą do kontroli bezpieczeństwa z bagażem.
* Mogą przepuścić w kolejce do kontroli maksymalnie `5` innych osób (dłuższe czekanie wywołuje frustrację i agresywne zachowanie, którego należy unikać za wszelką cenę).
* Każde wyjście z budynku muzeum jest ostateczne (bilet nie uprawnia do ponownego wejścia w tym samym dniu).

### Kontrola bezpieczeństwa (2 stanowiska równoległe)
* Przeprowadza drobiazgową kontrolę (skanowanie bagażu, bramki detekcyjne), aby zapobiec wnoszeniu przedmiotów niebezpiecznych oraz nadmiarowego bagażu.
* Dopuszcza bagaż podręczny o maksymalnych wymiarach `55x35x20 cm`; osoby z większymi walizkami i torbami nie są wpuszczane (brak przechowalni na miejscu).
* Na każdym z `2` stanowisk może znajdować się równocześnie maksymalnie `3` osoby.
* Jeśli na stanowisku kontrolowana jest równocześnie więcej niż `1` osoba, muszą to być osoby tej samej płci (nie dotyczy dzieci).
* Rejestruje wchodzących oraz niewpuszczonych zwiedzających i na bieżąco komunikuje się z kasą, aby ustalić liczbę osób, które weszły do muzeum.
* Rejestruje wszystkich wychodzących.
* Wstrzymuje wpuszczanie po **sygnał1** i wznawia po **sygnał2**.

---

## Harmonogram działania i logi

| Parametr / Dzień | Zasada działania |
| :--- | :--- |
| **Dni zamknięte** | Każdy **wtorek** oraz **1 stycznia**, **1 maja** i **25 grudnia** |
| **Poniedziałek, czwartek, sobota, niedziela** | Czynne w godzinach **9:00–18:00** |
| **Środa, piątek (nokturny)** | Wydłużone godziny otwarcia do **21:00** |
| **Opuszczanie sal wystawowych** | Rozpoczyna się na **30 minut** przed zamknięciem |
| **Raport / logi** | Przebieg symulacji zapisywany w pliku lub plikach tekstowych |

## Szczegółowe przypadki testowe

### T01 – Harmonogram i dni zamknięte
* **Obszar / Zasada:** Harmonogram otwarcia muzeum oraz rozpoczęcie opuszczania sal wystawowych.
* **Warunki początkowe / Dane wejściowe:**
  * Data symulacji przypada na dzień zamknięty (`wtorek`, `1 stycznia`, `1 maja`, `25 grudnia`) **lub** na dzień otwarty (`poniedziałek`, `czwartek`, `sobota`, `niedziela` w godz. `9:00–18:00` albo nokturn w `środę` i `piątek` do `21:00`).
  * Czas symulacji zbliża się do godziny zamknięcia.
* **Oczekiwany rezultat:**
  * W dni zamknięte muzeum pozostaje zamknięte i nie ma wejść zwiedzających.
  * W dni otwarte muzeum działa we wskazanych godzinach, a opuszczanie sal wystawowych rozpoczyna się na `30 minut` przed zamknięciem.

---

### T02 – Limit pojemności muzeum (N) i ostateczność wyjścia
* **Obszar / Zasada:** Maksymalna liczba zwiedzających w obiekcie oraz jednorazowość wejścia.
* **Warunki początkowe / Dane wejściowe:**
  * W muzeum przebywa już `N` osób, a kolejny zwiedzający próbuje wejść.
  * Zwiedzający, który był w muzeum, wychodzi z budynku i próbuje wejść ponownie tego samego dnia na ten sam bilet.
* **Oczekiwany rezultat:**
  * Liczba osób przebywających w muzeum w danym momencie nie przekracza `N`.
  * Ponowne wejście do budynku w tym samym dniu na ten sam bilet jest niemożliwe (każde wyjście jest ostateczne).

---

### T03 – Zakup biletów standardowych
* **Obszar / Zasada:** Cennik biletów standardowych oraz ewidencja w kasie (`K`).
* **Warunki początkowe / Dane wejściowe:**
  * Obywatel lub mieszkaniec EOG kupuje bilet standardowy w kasie (`K`).
  * Osoba spoza EOG kupuje bilet standardowy w kasie (`K`).
* **Oczekiwany rezultat:**
  * Kasa pobiera `22 PLN` od obywatela/mieszkańca EOG oraz `32 PLN` od osoby spoza EOG.
  * Kasa kontroluje i zapisuje liczbę sprzedanych biletów w danym dniu.

---

### T04 – Darmowy wstęp i darmowe wieczory
* **Obszar / Zasada:** Uprawnienia do bezpłatnego wejścia oraz obowiązek rezerwacji slotu online.
* **Warunki początkowe / Dane wejściowe:**
  * Osoba uprawniona do darmowego wstępu (`do 18. roku życia`, `do 26. roku życia` jako obywatel/rezydent UE/EOG lub w `pierwszy piątek miesiąca` z wyjątkiem lipca i sierpnia w godz. `18:00–21:45`) podchodzi do wejścia:
    1. Z wcześniejszą rezerwacją darmowej wejściówki online na konkretną godzinę.
    2. Bez wcześniejszej rezerwacji slotu online.
* **Oczekiwany rezultat:**
  * Wejście jest możliwe wyłącznie po wcześniejszej rezerwacji darmowego biletu online na konkretną godzinę.
  * Bez rezerwacji slotu wejście do muzeum jest niemożliwe.

---

### T05 – Wymiary bagażu i zwrot biletu w kasie
* **Obszar / Zasada:** Limit wymiarów bagażu podręcznego, brak przechowalni oraz procedura zwrotu i ponownej sprzedaży biletu.
* **Warunki początkowe / Dane wejściowe:**
  * Zwiedzający z zakupionym biletem podchodzi do kontroli z bagażem przekraczającym wymiary `55x35x20 cm`.
  * Po odmowie wejścia wraca do kasy (`K`) i oddaje bilet, a następnie w kasie pojawia się kolejny chętny.
* **Oczekiwany rezultat:**
  * Osoba z za dużym bagażem nie zostaje wpuszczona do muzeum (brak przechowalni na miejscu).
  * Kasa zwraca pieniądze po oddaniu biletu (dotyczy wyłącznie osób niewpuszczonych z powodu zbyt dużego bagażu i posiadających zakupiony bilet).
  * Zwrócony bilet może zostać ponownie sprzedany innym zwiedzającym.
