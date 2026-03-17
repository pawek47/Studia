package Zadania;

public class Punkt {
private final double x,y;
public Punkt(double x, double y) {
    this.x = x;
    this.y = y; 
}
public double getX() {
return x;
}
public double getY() {
return y;
}
@Override
public boolean equals(Object obj) {
Punkt other = (Punkt) obj;
if(other instanceof Punkt) {
    return this.x == other.x && this.y == other.y;
}
return false;
}
@Override
public int hashCode() {
return (int) (x*1000+y);
}
@Override
public String toString() {
return "Punkt("+x+","+y+")";
}

public static final Punkt O = new Punkt(0, 0);
public static final Punkt E_X = new Punkt(1, 0);
public static final Punkt E_Y = new Punkt(0, 1);
}
