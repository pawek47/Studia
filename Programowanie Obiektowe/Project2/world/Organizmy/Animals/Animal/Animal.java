package Organizmy.Animals.Animal;
import Organizmy.Organizm.Organizm;
import world.World;
import java.util.Random;

public abstract class Animal extends Organizm {
    protected static final Random random = new Random();

    protected static final int DIR_UP    = 0;
    protected static final int DIR_DOWN  = 1;
    protected static final int DIR_LEFT  = 2;
    protected static final int DIR_RIGHT = 3;

    @Override
    public void action() {
        age++;
        int[] move = randomMove(x, y, 1);
        tryMove(move[0], move[1]);
    }

    protected void tryMove(int nx, int ny) {
        if (!inBounds(nx, ny)) return;
        if (world.isOccupied(ny, nx)) {
            Organizm target = world.getAt(ny, nx);
            if (!target.didReturnAttack(this)) {
                target.collision(this);
            }
        } else {
            world.moveOrganism(this, nx, ny);
        }
    }

    protected int[] randomMove(int cx, int cy, int maxStep) {
        int dir = random.nextInt(4);
        int step = (maxStep > 1) ? (random.nextInt(maxStep) + 1) : 1;
        int nx = cx, ny = cy;
        switch (dir) {
            case DIR_UP:    ny -= step; break;
            case DIR_DOWN:  ny += step; break;
            case DIR_LEFT:  nx -= step; break;
            case DIR_RIGHT: nx += step; break;
        }
        return new int[]{nx, ny};
    }

    protected boolean inBounds(int nx, int ny) {
        return nx >= 0 && ny >= 0 && nx < world.getWidth() && ny < world.getHeight();
    }

    @Override
    public void collision(Organizm attacker) {
        // Same species: breed if old enough
        if (this.getClass() == attacker.getClass()) {
            if (this.age >= 25 && attacker.getAge() >= 25) {
                int[] pos = freeNeighbor(x, y);
                if (pos != null) {
                    createOffspring(pos[0], pos[1]);
                    world.addLog(getNameWhenWon() + " rozmnożyło się!");
                }
            }
            return;
        }
        fight(attacker);
    }

    protected void fight(Organizm attacker) {
        if (this.strength > attacker.getStrength()) {
            attacker.isDead = true;
            world.setAt(attacker.getY(), attacker.getX(), null);
            world.addLog(this.getNameWhenWon() + " pokonało " + attacker.getNameWhenDead());
        } else {
            world.setAt(attacker.getY(), attacker.getX(), null);
            attacker.setX(this.x);
            attacker.setY(this.y);
            world.setAt(this.y, this.x, attacker);
            this.isDead = true;
            world.addLog(attacker.getNameWhenWon() + " pokonało " + this.getNameWhenDead());
        }
    }

    protected int[] freeNeighbor(int cx, int cy) {
        int[][] dirs = {{0,-1},{0,1},{-1,0},{1,0}};
        for (int[] d : dirs) {
            int nx = cx + d[0], ny = cy + d[1];
            if (inBounds(nx, ny) && !world.isOccupied(ny, nx)) return new int[]{nx, ny};
        }
        return null;
    }

    @Override
    public boolean isAnimal() { return true; }
}
