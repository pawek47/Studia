package pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki.gory.beskidy;

import pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki.Wedrowka;

public class Droga extends Wedrowka {

    public Droga(double dlugoscGOT) {
        super(dlugoscGOT, 1);
    }

    @Override
    public String getNazwa() {
        return "Droga gruntowa (" + getDlugoscGOT() + " GOT)";
    }

}
