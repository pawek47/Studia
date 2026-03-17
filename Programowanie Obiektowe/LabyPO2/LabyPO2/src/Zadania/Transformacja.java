package Zadania;
public interface Transformacja{
Punkt transformuj(Punkt p) throws TransformacjaOdwrotnaNiepotrzebna;
Transformacja getTransformacjaOdwrotna()
throws BrakTransformacjiOdwrotnejException;
}