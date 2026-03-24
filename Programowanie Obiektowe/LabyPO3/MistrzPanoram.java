package pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki;

public class MistrzPanoram extends Czlowiek {

    public MistrzPanoram(String imie, String nazwisko, Plec plec) {
        super(imie, nazwisko, plec, 4.0, 3);
    }

    @Override
    public void reagujNaAtrakcje(Atrakcja atrakcja) {
        boolean toPanorama = atrakcja.getNazwa().toLowerCase().contains("panorama");

        if (toPanorama) {
            System.out.println("  " + getNazwa()
                    + ": \"O! Widzę Babią Górę, Pilsko, Turbacz i Gorce! Cudowne!\"");
            regeneruj(atrakcja.getCzasZwiedzaniaH() * 2.0);
            System.out.println("  " + getNazwa() + " zmęczenie po: "
                    + String.format("%.2f", getPoziomZmeczenia()));
        } else {
            System.out.println("  " + getNazwa() + ": \"Fajne, ale nie ma panoramy.\"");
            super.reagujNaAtrakcje(atrakcja);
        }
    }

    @Override
    public void reagujNaWedrowke(Wedrowka wedrowka, double czas) {
        System.out.println("  " + getNazwa() + ": \"Idę, bo czeka mnie panorama!\"");
        super.reagujNaWedrowke(wedrowka, czas);
    }
}