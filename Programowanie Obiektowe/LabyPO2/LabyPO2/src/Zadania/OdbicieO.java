package Zadania;

public class OdbicieO implements Transformacja{
    
    @Override
    public Punkt transformuj(Punkt p) throws TransformacjaOdwrotnaNiepotrzebna{
        if(p.getX()==0 || p.getY()==0){
            throw new TransformacjaOdwrotnaNiepotrzebna("Niepotrzebna Transformacja!");
        }
        else{
            return new Punkt((-1)*p.getX(),(-1)*p.getY());
        }
    }
    @Override
    public Transformacja getTransformacjaOdwrotna(){
            return this;
    }
    @Override
    public String toString(){
        return "Odbicie O";
    }
}
