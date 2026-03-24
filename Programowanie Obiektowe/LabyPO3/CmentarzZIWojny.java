package pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki.gory.beskidy;

import pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki.Atrakcja;

public class CmentarzZIWojny extends Atrakcja {

    private String miejscowosc;

    public CmentarzZIWojny(String miejscowosc) {
        super(1.0 / 3.0); // 20 minut = 1/3 godziny
        this.miejscowosc = miejscowosc;
    }

    @Override
    public String getNazwa() {
        return "Cmentarz z I Wojny Światowej w " + miejscowosc;
    }
}