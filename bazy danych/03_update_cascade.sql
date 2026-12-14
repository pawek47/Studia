USE GalerieSztuki;
GO

BEGIN TRANSACTION;
GO

SELECT id_galerii, nazwa FROM Galerie WHERE id_galerii IN (20, 120);
SELECT id_pracownika, imie, nazwisko, id_galerii FROM Pracownicy WHERE id_galerii IN (20, 120);
SELECT id_wystawy, tytul_wystawy, id_galerii     FROM Wystawy    WHERE id_galerii IN (20, 120);

UPDATE Galerie SET id_galerii = 120 WHERE id_galerii = 20;

SELECT id_galerii, nazwa FROM Galerie WHERE id_galerii IN (20, 120);
SELECT id_pracownika, imie, nazwisko, id_galerii FROM Pracownicy WHERE id_galerii IN (20, 120);
SELECT id_wystawy, tytul_wystawy, id_galerii     FROM Wystawy    WHERE id_galerii IN (20, 120);
GO

SELECT id_faktury, numer_faktury, id_dziela    FROM Faktury                   WHERE id_dziela IN (21, 121);
SELECT id_przegladu, id_dziela, data_przegladu FROM Przeglady_konserwatorskie WHERE id_dziela IN (21, 121);

UPDATE Dziela_sztuki SET id_dziela_sztuki = 121 WHERE id_dziela_sztuki = 21;

SELECT id_faktury, numer_faktury, id_dziela    FROM Faktury                   WHERE id_dziela IN (21, 121);
SELECT id_przegladu, id_dziela, data_przegladu FROM Przeglady_konserwatorskie WHERE id_dziela IN (21, 121);
GO

SELECT id_wystawy, id_dziela, numer_sali FROM Eksponaty_wystawy WHERE id_dziela IN (4, 104);
SELECT id_przegladu, id_dziela FROM Przeglady_konserwatorskie   WHERE id_dziela IN (4, 104);

UPDATE Dziela_sztuki SET id_dziela_sztuki = 104 WHERE id_dziela_sztuki = 4;

SELECT id_wystawy, id_dziela, numer_sali FROM Eksponaty_wystawy WHERE id_dziela IN (4, 104);
SELECT id_przegladu, id_dziela FROM Przeglady_konserwatorskie   WHERE id_dziela IN (4, 104);
GO

SELECT id_faktury, numer_faktury, id_pracownika FROM Faktury WHERE id_pracownika IN (21, 121);

UPDATE Pracownicy SET id_pracownika = 121 WHERE id_pracownika = 21;

SELECT id_faktury, numer_faktury, id_pracownika FROM Faktury WHERE id_pracownika IN (21, 121);
GO

SELECT id_dziela_sztuki, tytul, id_artysty FROM Dziela_sztuki WHERE id_artysty IN (13, 113);

UPDATE Artysta SET id_artysty = 113 WHERE id_artysty = 13;

SELECT id_dziela_sztuki, tytul, id_artysty FROM Dziela_sztuki WHERE id_artysty IN (13, 113);
GO

SELECT id_dziela_sztuki, tytul, id_kategorii FROM Dziela_sztuki WHERE id_kategorii IN (5, 50);

UPDATE Kategorie SET id_kategorii = 50 WHERE id_kategorii = 5;

SELECT id_dziela_sztuki, tytul, id_kategorii FROM Dziela_sztuki WHERE id_kategorii IN (5, 50);
GO

SELECT id_wystawy, id_dziela, numer_sali FROM Eksponaty_wystawy WHERE id_wystawy IN (7, 107);

UPDATE Wystawy SET id_wystawy = 107 WHERE id_wystawy = 7;

SELECT id_wystawy, id_dziela, numer_sali FROM Eksponaty_wystawy WHERE id_wystawy IN (7, 107);
GO

SELECT id_faktury, numer_faktury, id_klienta FROM Faktury WHERE id_klienta IN (3, 103);

UPDATE Klienci SET id_klienta = 103 WHERE id_klienta = 3;

SELECT id_faktury, numer_faktury, id_klienta FROM Faktury WHERE id_klienta IN (3, 103);
GO

ROLLBACK TRANSACTION;
GO
