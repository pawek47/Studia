package Zadania;

public class OdbicieOY implements Transformacja{
    
    @Override
    public Punkt transformuj(Punkt p) throws TransformacjaOdwrotnaNiepotrzebna{
        if(p.getY()==0){
            throw new TransformacjaOdwrotnaNiepotrzebna("Niepotrzebna Transformacja!");
        }
        else{
            return new Punkt(p.getX(),p.getY()*(-1));
        }
    }
    @Override
    public Transformacja getTransformacjaOdwrotna(){
            return this;
    }
    @Override
    public String toString(){
        return "Odbicie OY";
    }
}
