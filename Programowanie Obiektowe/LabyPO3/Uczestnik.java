package pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki;

public interface Uczestnik {

    double getPredkosc();

    double getPoziomZmeczenia();

    String getNazwa();

    void reagujNaWedrowke(Wedrowka wedrowka, double czas);

    void reagujNaAtrakcje(Atrakcja atrakcja);
}