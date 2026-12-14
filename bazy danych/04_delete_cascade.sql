USE GalerieSztuki;
GO

BEGIN TRANSACTION;
GO

SELECT id_wystawy, tytul_wystawy FROM Wystawy WHERE id_wystawy = 1;
SELECT id_wystawy, id_dziela, numer_sali FROM Eksponaty_wystawy WHERE id_wystawy = 1;

DELETE FROM Wystawy WHERE id_wystawy = 1;

SELECT id_wystawy, tytul_wystawy FROM Wystawy WHERE id_wystawy = 1;
SELECT id_wystawy, id_dziela, numer_sali FROM Eksponaty_wystawy WHERE id_wystawy = 1;
SELECT id_dziela_sztuki, tytul FROM Dziela_sztuki WHERE id_dziela_sztuki IN (1, 4);
GO

SELECT id_dziela_sztuki, tytul FROM Dziela_sztuki WHERE id_dziela_sztuki = 3;
SELECT id_przegladu, id_dziela, ocena_stanu FROM Przeglady_konserwatorskie WHERE id_dziela = 3;
SELECT id_wystawy, id_dziela FROM Eksponaty_wystawy WHERE id_dziela = 3;

DELETE FROM Dziela_sztuki WHERE id_dziela_sztuki = 3;

SELECT id_dziela_sztuki, tytul FROM Dziela_sztuki WHERE id_dziela_sztuki = 3;
SELECT id_przegladu, id_dziela, ocena_stanu FROM Przeglady_konserwatorskie WHERE id_dziela = 3;
SELECT id_wystawy, id_dziela FROM Eksponaty_wystawy WHERE id_dziela = 3;
GO

SELECT id_galerii, nazwa FROM Galerie WHERE id_galerii = 20;
SELECT id_pracownika, imie, nazwisko, id_galerii FROM Pracownicy WHERE id_galerii = 20;
SELECT id_wystawy, tytul_wystawy, id_galerii FROM Wystawy WHERE id_galerii = 20;
SELECT id_wystawy, id_dziela FROM Eksponaty_wystawy WHERE id_wystawy = 20;

DELETE FROM Galerie WHERE id_galerii = 20;

SELECT id_galerii, nazwa FROM Galerie WHERE id_galerii = 20;
SELECT id_pracownika, imie, nazwisko FROM Pracownicy WHERE id_pracownika = 20;
SELECT id_wystawy, tytul_wystawy FROM Wystawy WHERE id_wystawy = 20;
SELECT id_wystawy, id_dziela FROM Eksponaty_wystawy WHERE id_wystawy = 20;
SELECT id_dziela_sztuki, tytul FROM Dziela_sztuki WHERE id_dziela_sztuki IN (15, 20);
GO

UPDATE Dziela_sztuki SET id_kategorii = 6 WHERE id_kategorii = 12;
DELETE FROM Kategorie WHERE id_kategorii = 12;

SELECT id_kategorii, nazwa FROM Kategorie ORDER BY id_kategorii;
GO

ROLLBACK TRANSACTION;
GO
