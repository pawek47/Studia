package pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki;

public class BeskidzkiPiechur extends Czlowiek {

    public BeskidzkiPiechur(String imie, String nazwisko, Plec plec) {
        super(imie, nazwisko, plec, 3.5, 3);
    }

    @Override
    protected void aktualizujZmeczenie(double czas) {
        // Zmęczenie rośnie wolniej: t/20h zamiast t/18h
        super.aktualizujZmeczenie(czas * (18.0 / 20.0));
    }

    @Override
    protected void regeneruj(double czas) {
        // Regeneracja też wolniejsza: t/20h
        super.regeneruj(czas * (18.0 / 20.0));
    }

    @Override
    public void reagujNaAtrakcje(Atrakcja atrakcja) {
        boolean toCerkiew = atrakcja.getNazwa().toLowerCase().contains("cerkiew");

        if (toCerkiew) {
            System.out.println("  " + getNazwa()
                    + ": \"Przepiękna! Mogę tu siedzieć godzinami...\"");
            // Regeneruje się 2x szybciej w cerkwi
            super.regeneruj(atrakcja.getCzasZwiedzaniaH() * 2.0 * (18.0 / 20.0));
            System.out.println("  " + getNazwa() + " zmęczenie po: "
                    + String.format("%.2f", getPoziomZmeczenia()));
        } else {
            System.out.println("  " + getNazwa() + ": \"Ładne, ale wolę cerkwie.\"");
            super.reagujNaAtrakcje(atrakcja);
        }
    }

    @Override
    public void reagujNaWedrowke(Wedrowka wedrowka, double czas) {
        System.out.println("  " + getNazwa() + ": \"Krok za krokiem, dojdziemy.\"");
        aktualizujZmeczenie(czas);
        System.out.println("  " + getNazwa() + " zmęczenie po: "
                + String.format("%.2f", getPoziomZmeczenia()));
    }
}