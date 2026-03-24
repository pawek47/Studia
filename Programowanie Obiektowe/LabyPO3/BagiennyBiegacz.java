package pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki;

public class LesnyBiegacz extends Czlowiek {

    public LesnyBiegacz(String imie, String nazwisko, Plec plec) {
        super(imie, nazwisko, plec, 6.0, 4);
    }

    @Override
    public void reagujNaAtrakcje(Atrakcja atrakcja) {
        boolean toCmentarz = atrakcja.getNazwa().toLowerCase().contains("cmentarz");

        if (toCmentarz) {
            System.out.println("  " + getNazwa()
                    + ": \"Niesamowite miejsce. Czytam każdy nagrobek z szacunkiem.\"");
            regeneruj(atrakcja.getCzasZwiedzaniaH() * 2.0);
            System.out.println("  " + getNazwa() + " zmęczenie po: "
                    + String.format("%.2f", getPoziomZmeczenia()));
        } else {
            System.out.println("  " + getNazwa() + ": \"OK, ale nie ma tu cmentarza.\"");
            super.reagujNaAtrakcje(atrakcja);
        }
    }

    @Override
    public void reagujNaWedrowke(Wedrowka wedrowka, double czas) {
        System.out.println("  " + getNazwa() + ": \"Biegnę przodem, zaraz wracam!\"");
        super.reagujNaWedrowke(wedrowka, czas);
    }
}