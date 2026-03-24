package pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki.gory.beskidy;

import pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki.Wedrowka;

public class Las extends Wedrowka {

    public Las(double dlugoscGOT) {
        super(dlugoscGOT, 3);
    }

    @Override
    public String getNazwa() {
        return "Las (" + getDlugoscGOT() + " GOT)";
    }

    @Override
    public double modyfikujPredkoscGrupy(double predkoscGrupy) {
        // Las spowalnia grupę o połowę
        return predkoscGrupy * 0.5;
    }
}