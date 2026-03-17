package Zadania;

import java.lang.Math;
public class Obrot implements Transformacja{
    private double kat;
    public Obrot(double kat){
        this.kat = kat;
    }
    @Override
    public Punkt transformuj(Punkt p) {
        double x = p.getX()*Math.cos(kat) - p.getY()*Math.sin(kat);
        double y = p.getX()*Math.sin(kat) + p.getY()*Math.cos(kat);
        return new Punkt(x, y);
    }
    @Override
    public Transformacja getTransformacjaOdwrotna() {
        return new Obrot(-kat);
    }
    public double getKat(){
        return kat;
    }
    public String toString(){
        return "Obrot o kat "+kat+" radianow";
    }
    
}
