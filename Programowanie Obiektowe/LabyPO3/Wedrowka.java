package pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki;

public abstract class Wedrowka implements ElementWycieczki {

    // Długość trasy w GOTach (1 GOT = ok. 1 km w górach)
    private double dlugoscGOT;

    // Trudność nawigacyjna w skali 1-5
    private int trudnoscNawigacyjna;

    public Wedrowka(double dlugoscGOT, int trudnoscNawigacyjna) {
        this.dlugoscGOT = dlugoscGOT;
        this.trudnoscNawigacyjna = trudnoscNawigacyjna;
    }

    public double getDlugoscGOT() {
        return dlugoscGOT;
    }

    public int getTrudnoscNawigacyjna() {
        return trudnoscNawigacyjna;
    }

    public double modyfikujPredkoscGrupy(double predkoscGrupy) {
        return predkoscGrupy;
    }
}