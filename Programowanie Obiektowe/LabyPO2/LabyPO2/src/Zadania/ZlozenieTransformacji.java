package Zadania;

public class ZlozenieTransformacji implements Transformacja {
    private final Transformacja[] transformacje;
    
    public ZlozenieTransformacji(Transformacja[] transformacje) {
        this.transformacje = transformacje;
    }
    @Override
    public Punkt transformuj(Punkt p) throws TransformacjaOdwrotnaNiepotrzebna {
    Punkt aktualny = p;
    for (int i = 0; i < transformacje.length; i++) {
        aktualny = transformacje[i].transformuj(aktualny);
    }
    return aktualny;
    }
    @Override
    public Transformacja getTransformacjaOdwrotna() throws BrakTransformacjiOdwrotnejException {
    Transformacja[] odwrotne = new Transformacja[transformacje.length];
    for (int i = 0; i < transformacje.length; i++) {
        odwrotne[i] = transformacje[transformacje.length - 1 - i].getTransformacjaOdwrotna();
    }
    return new ZlozenieTransformacji(odwrotne);
    }
    @Override
    public String toString() {
    String wynik = "Złożenie transformacji: ";
    for (int i = 0; i < transformacje.length; i++) {
        wynik += transformacje[i].toString();
        if (i < transformacje.length - 1) wynik += " -> ";
    }
    return wynik;
    }
        
}