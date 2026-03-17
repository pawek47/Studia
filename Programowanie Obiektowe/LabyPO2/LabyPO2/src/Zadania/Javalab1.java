package Zadania;
public class Javalab1 {
    public static void main(String[] args) {
    try{
        Punkt p1 = new Punkt(1,1);
        System.out.println("Punkt startowy: "+p1);
        Transformacja trans[] = new Transformacja[6];
        trans[0] = new OdbicieOX();
        trans[1] = new OdbicieOY();
        trans[2] = new OdbicieO();
        trans[3] = new Translacja(2,2);
        trans[4] = new Skalowanie(2,2);
        trans[5] = new Obrot(Math.PI / 2);
        Transformacja zlozenie = new ZlozenieTransformacji(trans);
        if(p1.equals(zlozenie.getTransformacjaOdwrotna().transformuj(zlozenie.transformuj(p1)))){
            System.out.println("Punkty sa rowne");
        }
        else{
            System.out.println("Punkty sa rozne");
        }
    }
    catch(TransformacjaOdwrotnaNiepotrzebna e){
        System.out.println(e.getMessage());
    }
    catch(BrakTransformacjiOdwrotnejException e){
        System.out.println(e.getMessage());
   }
}
}