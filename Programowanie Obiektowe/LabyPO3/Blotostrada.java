package pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki.gory.beskidy;

import pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki.Wedrowka;

public class Blotostrada extends Wedrowka {

    public Blotostrada(double dlugoscGOT) {
        super(dlugoscGOT, 2);
    }

    @Override
    public String getNazwa() {
        return "Błotostrada (" + getDlugoscGOT() + " GOT)";
    }

    @Override
    public double modyfikujPredkoscGrupy(double predkoscGrupy) {
        return predkoscGrupy * 0.75;
    }
}