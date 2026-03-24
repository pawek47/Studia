package pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki;

public class PrzewodnikStudencki extends Student {

    public PrzewodnikStudencki(String imie, String nazwisko, Plec plec, String kierunek) {
        super(imie, nazwisko, plec, kierunek);
    }

    @Override
    public double getPredkosc() {
        return (1.0 - getPoziomZmeczenia()) * 5.0;
    }

    @Override
    public void reagujNaAtrakcje(Atrakcja atrakcja) {
        String nazwa = atrakcja.getNazwa().toLowerCase();
        if (nazwa.contains("cerkiew")) {
            System.out.println("  " + getNazwa()
                    + ": \"Ta cerkiew pochodzi z XVIII wieku, zbudowana przez Łemków!\"");
        } else if (nazwa.contains("cmentarz")) {
            System.out.println("  " + getNazwa()
                    + ": \"Tu spoczywają żołnierze z I Wojny Światowej, zaprojektował to Dušan Jurkovič.\"");
        } else if (nazwa.contains("panorama")) {
            System.out.println("  " + getNazwa()
                    + ": \"Z lewej widać Babią Górę, z prawej Pilsko!\"");
        } else {
            System.out.println("  " + getNazwa() + ": \"Ciekawe miejsce!\"");
        }
        super.reagujNaAtrakcje(atrakcja);
    }

    @Override
    public void reagujNaWedrowke(Wedrowka wedrowka, double czas) {
        System.out.println("  " + getNazwa() + ": \"Znam tę trasę na pamięć, chodźcie!\"");
        super.reagujNaWedrowke(wedrowka, czas);
    }
}