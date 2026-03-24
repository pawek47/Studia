package pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki;

public abstract class Czlowiek implements Uczestnik {

    public enum Plec { MEZCZYZNA, KOBIETA }

    private String imie;
    private String nazwisko;
    private Plec plec;

    private double poziomZmeczenia = 0.0;

    private double maksymalnaPredkosc;

    private int umiejetnosciNawigacyjne;

    public Czlowiek(String imie, String nazwisko, Plec plec,
                    double maksymalnaPredkosc, int umiejetnosciNawigacyjne) {
        this.imie = imie;
        this.nazwisko = nazwisko;
        this.plec = plec;
        this.maksymalnaPredkosc = maksymalnaPredkosc;
        this.umiejetnosciNawigacyjne = umiejetnosciNawigacyjne;
    }

    @Override
    public String getNazwa() {
        return imie + " " + nazwisko;
    }

    @Override
    public double getPoziomZmeczenia() {
        return poziomZmeczenia;
    }

    @Override
    public double getPredkosc() {
        return (1.0 - poziomZmeczenia) * maksymalnaPredkosc;
    }

    public int getUmiejetnosciNawigacyjne() {
        return umiejetnosciNawigacyjne;
    }

    protected void aktualizujZmeczenie(double czas) {
        poziomZmeczenia += czas / 18.0;
        if (poziomZmeczenia > 1.0) poziomZmeczenia = 1.0;
    }

    protected void regeneruj(double czas) {
        poziomZmeczenia -= czas / 18.0;
        if (poziomZmeczenia < 0.0) poziomZmeczenia = 0.0;
    }

    @Override
    public void reagujNaWedrowke(Wedrowka wedrowka, double czas) {
        System.out.println("  " + getNazwa() + " idzie przez: " + wedrowka.getNazwa()
                + " (zmęczenie przed: " + String.format("%.2f", poziomZmeczenia) + ")");
        aktualizujZmeczenie(czas);
        System.out.println("  " + getNazwa() + " zmęczenie po: "
                + String.format("%.2f", poziomZmeczenia));
    }

    @Override
    public void reagujNaAtrakcje(Atrakcja atrakcja) {
        System.out.println("  " + getNazwa() + " zwiedza: " + atrakcja.getNazwa()
                + " (zmęczenie przed: " + String.format("%.2f", poziomZmeczenia) + ")");
        regeneruj(atrakcja.getCzasZwiedzaniaH());
        System.out.println("  " + getNazwa() + " zmęczenie po: "
                + String.format("%.2f", poziomZmeczenia));
    }
}