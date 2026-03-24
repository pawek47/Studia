package pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki;

public class Student extends Czlowiek {

    private String kierunek;

    public Student(String imie, String nazwisko, Plec plec, String kierunek) {
        super(imie, nazwisko, plec, 4.0, 3);
        this.kierunek = kierunek;
    }

    public String getKierunek() {
        return kierunek;
    }

    @Override
    public void reagujNaWedrowke(Wedrowka wedrowka, double czas) {
        System.out.println("  " + getNazwa() + " (student " + kierunek + "): "
                + "\"No to lecimy!\"");
        super.reagujNaWedrowke(wedrowka, czas);
    }

    @Override
    public void reagujNaAtrakcje(Atrakcja atrakcja) {
        System.out.println("  " + getNazwa() + " (student " + kierunek + "): "
                + "\"Fajne miejsce, robie zdjęcie na insta!\"");
        super.reagujNaAtrakcje(atrakcja);
    }
}