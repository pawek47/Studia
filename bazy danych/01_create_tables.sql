IF DB_ID(N'GalerieSztuki') IS NULL
    CREATE DATABASE GalerieSztuki;
GO

USE GalerieSztuki;
GO

CREATE TABLE Kategorie (
    id_kategorii    INT            NOT NULL,
    nazwa           NVARCHAR(50)   NOT NULL,
    opis            NVARCHAR(MAX)  NULL,
    CONSTRAINT pk_kategorie PRIMARY KEY (id_kategorii),
    CONSTRAINT uq_kategorie_nazwa UNIQUE (nazwa),
    CONSTRAINT ck_kategorie_id CHECK (id_kategorii > 0),
    CONSTRAINT ck_kategorie_nazwa CHECK (LEN(LTRIM(nazwa)) >= 2)
);
GO

CREATE TABLE Artysta (
    id_artysty        INT            NOT NULL,
    imie              NVARCHAR(50)   NOT NULL,
    nazwisko          NVARCHAR(80)   NOT NULL,
    data_urodzenia    DATE           NULL,
    data_smierci      DATE           NULL,
    kraj_pochodzenia  NVARCHAR(60)   NULL,
    CONSTRAINT pk_artysta PRIMARY KEY (id_artysty),
    CONSTRAINT ck_artysta_id CHECK (id_artysty > 0),
    CONSTRAINT ck_artysta_daty CHECK (
        data_smierci IS NULL
        OR (data_urodzenia IS NOT NULL AND data_smierci > data_urodzenia)
    ),
    CONSTRAINT ck_artysta_data_ur CHECK (data_urodzenia IS NULL OR data_urodzenia <= CAST(GETDATE() AS DATE)),
    CONSTRAINT ck_artysta_data_sm CHECK (data_smierci IS NULL OR data_smierci <= CAST(GETDATE() AS DATE))
);
GO

CREATE TABLE Galerie (
    id_galerii    INT             NOT NULL,
    nazwa         NVARCHAR(100)   NOT NULL,
    miasto        NVARCHAR(60)    NOT NULL,
    kod_pocztowy  VARCHAR(6)      NOT NULL,
    ulica         NVARCHAR(100)   NOT NULL,
    telefon       VARCHAR(20)     NULL,
    mail          VARCHAR(100)    NULL,
    CONSTRAINT pk_galerie PRIMARY KEY (id_galerii),
    CONSTRAINT uq_galerie_nazwa UNIQUE (nazwa),
    CONSTRAINT ck_galerie_id CHECK (id_galerii > 0),
    CONSTRAINT ck_galerie_kod CHECK (kod_pocztowy LIKE '[0-9][0-9]-[0-9][0-9][0-9]'),
    CONSTRAINT ck_galerie_tel CHECK (
        telefon IS NULL
        OR (telefon NOT LIKE '%[^0-9 +]%' AND telefon NOT LIKE '_%+%' AND LEN(telefon) BETWEEN 9 AND 20)
    ),
    CONSTRAINT ck_galerie_mail CHECK (
        mail IS NULL OR (mail LIKE '%_@_%._%' AND mail NOT LIKE '%@%@%' AND mail NOT LIKE '% %')
    )
);
GO

CREATE UNIQUE INDEX uq_galerie_mail ON Galerie (mail) WHERE mail IS NOT NULL;
GO

CREATE TABLE Pracownicy (
    id_pracownika  INT            NOT NULL,
    id_galerii     INT            NOT NULL,
    imie           NVARCHAR(50)   NOT NULL,
    nazwisko       NVARCHAR(80)   NOT NULL,
    stanowisko     NVARCHAR(30)   NOT NULL,
    CONSTRAINT pk_pracownicy PRIMARY KEY (id_pracownika),
    CONSTRAINT fk_pracownicy_galerie FOREIGN KEY (id_galerii)
        REFERENCES Galerie (id_galerii)
        ON UPDATE CASCADE ON DELETE CASCADE,
    CONSTRAINT ck_pracownicy_id CHECK (id_pracownika > 0),
    CONSTRAINT ck_pracownicy_stanowisko CHECK (
        stanowisko IN (N'kurator', N'sprzedawca', N'kierownik', N'konserwator', N'przewodnik')
    )
);
GO

CREATE TABLE Dziela_sztuki (
    id_dziela_sztuki   INT             NOT NULL,
    id_artysty         INT             NOT NULL,
    id_kategorii       INT             NOT NULL,
    id_galerii         INT             NULL,
    tytul              NVARCHAR(150)   NOT NULL,
    data_powstania     VARCHAR(20)     NULL,
    wymiary            VARCHAR(40)     NULL,
    status_dostepnosci VARCHAR(20)     NOT NULL
        CONSTRAINT df_dziela_status DEFAULT 'dostepne',
    cena_wywolawcza    DECIMAL(12,2)   NULL,
    czy_na_sprzedaz    BIT             NOT NULL
        CONSTRAINT df_dziela_sprzedaz DEFAULT 0,
    CONSTRAINT pk_dziela_sztuki PRIMARY KEY (id_dziela_sztuki),
    CONSTRAINT fk_dziela_artysta FOREIGN KEY (id_artysty)
        REFERENCES Artysta (id_artysty)
        ON UPDATE CASCADE ON DELETE NO ACTION,
    CONSTRAINT fk_dziela_kategorie FOREIGN KEY (id_kategorii)
        REFERENCES Kategorie (id_kategorii)
        ON UPDATE CASCADE ON DELETE NO ACTION,
    CONSTRAINT fk_dziela_galerie FOREIGN KEY (id_galerii)
        REFERENCES Galerie (id_galerii)
        ON UPDATE NO ACTION ON DELETE NO ACTION,
    CONSTRAINT ck_dziela_id CHECK (id_dziela_sztuki > 0),
    CONSTRAINT ck_dziela_status CHECK (
        status_dostepnosci IN ('dostepne', 'wystawione', 'w_konserwacji', 'wypozyczone', 'sprzedane')
    ),
    CONSTRAINT ck_dziela_cena CHECK (cena_wywolawcza IS NULL OR cena_wywolawcza > 0),
    CONSTRAINT ck_dziela_sprzedaz_cena CHECK (czy_na_sprzedaz = 0 OR cena_wywolawcza IS NOT NULL),
    CONSTRAINT ck_dziela_wymiary CHECK (
        wymiary IS NULL OR (wymiary LIKE '[0-9]%x%[0-9] cm' AND wymiary NOT LIKE '%[^0-9x .cm]%')
    )
);
GO

CREATE TABLE Przeglady_konserwatorskie (
    id_przegladu        INT             NOT NULL,
    id_dziela           INT             NOT NULL,
    data_przegladu      DATE            NOT NULL,
    ocena_stanu         VARCHAR(20)     NOT NULL,
    uwagi_konserwatora  NVARCHAR(MAX)   NULL,
    CONSTRAINT pk_przeglady PRIMARY KEY (id_przegladu),
    CONSTRAINT fk_przeglady_dziela FOREIGN KEY (id_dziela)
        REFERENCES Dziela_sztuki (id_dziela_sztuki)
        ON UPDATE CASCADE ON DELETE CASCADE,
    CONSTRAINT ck_przeglady_id CHECK (id_przegladu > 0),
    CONSTRAINT ck_przeglady_ocena CHECK (
        ocena_stanu IN ('bardzo dobry', 'dobry', 'zadowalajacy', 'zly', 'krytyczny')
    ),
    CONSTRAINT ck_przeglady_data CHECK (data_przegladu <= CAST(GETDATE() AS DATE))
);
GO

CREATE TABLE Wystawy (
    id_wystawy        INT             NOT NULL,
    id_galerii        INT             NOT NULL,
    id_kuratora       INT             NOT NULL,
    tytul_wystawy     NVARCHAR(150)   NOT NULL,
    data_rozpoczecia  DATE            NOT NULL,
    data_zakonczenia  DATE            NULL,
    CONSTRAINT pk_wystawy PRIMARY KEY (id_wystawy),
    CONSTRAINT fk_wystawy_galerie FOREIGN KEY (id_galerii)
        REFERENCES Galerie (id_galerii)
        ON UPDATE CASCADE ON DELETE CASCADE,
    CONSTRAINT fk_wystawy_kurator FOREIGN KEY (id_kuratora)
        REFERENCES Pracownicy (id_pracownika)
        ON UPDATE NO ACTION ON DELETE NO ACTION,
    CONSTRAINT ck_wystawy_id CHECK (id_wystawy > 0),
    CONSTRAINT ck_wystawy_daty CHECK (data_zakonczenia IS NULL OR data_zakonczenia >= data_rozpoczecia)
);
GO

CREATE TABLE Eksponaty_wystawy (
    id_wystawy  INT           NOT NULL,
    id_dziela   INT           NOT NULL,
    numer_sali  VARCHAR(10)   NULL,
    CONSTRAINT pk_eksponaty_wystawy PRIMARY KEY (id_wystawy, id_dziela),
    CONSTRAINT fk_eksponaty_wystawy FOREIGN KEY (id_wystawy)
        REFERENCES Wystawy (id_wystawy)
        ON UPDATE CASCADE ON DELETE CASCADE,
    CONSTRAINT fk_eksponaty_dziela FOREIGN KEY (id_dziela)
        REFERENCES Dziela_sztuki (id_dziela_sztuki)
        ON UPDATE CASCADE ON DELETE CASCADE,
    CONSTRAINT ck_eksponaty_sala CHECK (
        numer_sali IS NULL OR (numer_sali NOT LIKE '%[^A-Z0-9]%' AND LEN(numer_sali) BETWEEN 1 AND 4)
    )
);
GO

CREATE TABLE Klienci (
    id_klienta   INT             NOT NULL,
    typ_klienta  VARCHAR(20)     NOT NULL,
    imie         NVARCHAR(50)    NULL,
    nazwisko     NVARCHAR(80)    NULL,
    nazwa_firmy  NVARCHAR(150)   NULL,
    nip          VARCHAR(10)     NULL,
    email        VARCHAR(100)    NULL,
    telefon      VARCHAR(20)     NULL,
    adres        NVARCHAR(200)   NULL,
    CONSTRAINT pk_klienci PRIMARY KEY (id_klienta),
    CONSTRAINT ck_klienci_id CHECK (id_klienta > 0),
    CONSTRAINT ck_klienci_typ CHECK (typ_klienta IN ('osoba_prywatna', 'firma')),
    CONSTRAINT ck_klienci_dane CHECK (
        (typ_klienta = 'osoba_prywatna' AND imie IS NOT NULL AND nazwisko IS NOT NULL)
        OR
        (typ_klienta = 'firma' AND nazwa_firmy IS NOT NULL AND nip IS NOT NULL)
    ),
    CONSTRAINT ck_klienci_nip CHECK (nip IS NULL OR (LEN(nip) = 10 AND nip NOT LIKE '%[^0-9]%')),
    CONSTRAINT ck_klienci_email CHECK (
        email IS NULL OR (email LIKE '%_@_%._%' AND email NOT LIKE '%@%@%' AND email NOT LIKE '% %')
    ),
    CONSTRAINT ck_klienci_tel CHECK (
        telefon IS NULL
        OR (telefon NOT LIKE '%[^0-9 +]%' AND telefon NOT LIKE '_%+%' AND LEN(telefon) BETWEEN 9 AND 20)
    ),
    CONSTRAINT ck_klienci_kontakt CHECK (email IS NOT NULL OR telefon IS NOT NULL)
);
GO

CREATE UNIQUE INDEX uq_klienci_nip   ON Klienci (nip)   WHERE nip   IS NOT NULL;
CREATE UNIQUE INDEX uq_klienci_email ON Klienci (email) WHERE email IS NOT NULL;
GO

CREATE TABLE Faktury (
    id_faktury        INT             NOT NULL,
    numer_faktury     VARCHAR(20)     NOT NULL,
    id_klienta        INT             NOT NULL,
    id_dziela         INT             NOT NULL,
    id_pracownika     INT             NOT NULL,
    data_sprzedazy    DATE            NOT NULL
        CONSTRAINT df_faktury_data DEFAULT CAST(GETDATE() AS DATE),
    kwota_sprzedazy   DECIMAL(12,2)   NOT NULL,
    metoda_platnosci  VARCHAR(20)     NOT NULL,
    status_platnosci  VARCHAR(20)     NOT NULL
        CONSTRAINT df_faktury_status DEFAULT 'oczekujaca',
    CONSTRAINT pk_faktury PRIMARY KEY (id_faktury),
    CONSTRAINT uq_faktury_numer UNIQUE (numer_faktury),
    CONSTRAINT uq_faktury_dzielo UNIQUE (id_dziela),
    CONSTRAINT fk_faktury_klienci FOREIGN KEY (id_klienta)
        REFERENCES Klienci (id_klienta)
        ON UPDATE CASCADE ON DELETE NO ACTION,
    CONSTRAINT fk_faktury_dziela FOREIGN KEY (id_dziela)
        REFERENCES Dziela_sztuki (id_dziela_sztuki)
        ON UPDATE CASCADE ON DELETE NO ACTION,
    CONSTRAINT fk_faktury_pracownicy FOREIGN KEY (id_pracownika)
        REFERENCES Pracownicy (id_pracownika)
        ON UPDATE CASCADE ON DELETE NO ACTION,
    CONSTRAINT ck_faktury_id CHECK (id_faktury > 0),
    CONSTRAINT ck_faktury_numer CHECK (numer_faktury LIKE 'FV/[0-9][0-9][0-9][0-9]/[0-9][0-9][0-9]'),
    CONSTRAINT ck_faktury_kwota CHECK (kwota_sprzedazy > 0),
    CONSTRAINT ck_faktury_metoda CHECK (metoda_platnosci IN ('gotowka', 'karta', 'przelew', 'blik')),
    CONSTRAINT ck_faktury_status CHECK (status_platnosci IN ('oczekujaca', 'oplacona', 'anulowana')),
    CONSTRAINT ck_faktury_data CHECK (data_sprzedazy <= CAST(GETDATE() AS DATE))
);
GO
