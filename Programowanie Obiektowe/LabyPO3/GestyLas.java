package pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki.gory.beskidy;

import pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki.Wedrowka;

public class GestyLas extends Wedrowka {

    public GestyLas(double dlugoscGOT) {
        super(dlugoscGOT, 5);
    }

    @Override
    public String getNazwa() {
        return "Gęsty Las (" + getDlugoscGOT() + " GOT)";
    }

    @Override
    public double modyfikujPredkoscGrupy(double predkoscGrupy) {
        return predkoscGrupy * 0.3;
    }
}