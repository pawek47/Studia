package pl.edu.pg.eti.ksg.po.lab2.symulatorwycieczki;

import java.util.ArrayList;
import java.util.List;

public class Wycieczka {

    private String nazwa;
    private List<ElementWycieczki> elementy = new ArrayList<>();

    public Wycieczka(String nazwa) {
        this.nazwa = nazwa;
    }

    public void dodajElement(ElementWycieczki element) {
        elementy.add(element);
    }

    public List<ElementWycieczki> getElementy() {
        return elementy;
    }

    public String getNazwa() {
        return nazwa;
    }
}