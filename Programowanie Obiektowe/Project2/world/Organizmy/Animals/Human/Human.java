package Organizmy.Animals.Human;
import Organizmy.Animals.Animal.Animal;
import Organizmy.Organizm.Organizm;
import world.World;
import java.awt.Color;

public class Human extends Animal {
    private int direction = -1; 
    private boolean didMove = false;

    private boolean shieldActive    = false;
    private boolean shieldCooldown  = false;
    private int     shieldTurns     = 0;
    private int     cooldownTurns   = 0;
    private boolean canActivate     = true;

    public Human(World world, int x, int y) {
        this.world = world;
        this.x = x; this.y = y;
        this.strength = 5;
        this.initiative = 4;
        world.addOrganism(this);
    }
    public Human(World world) {
        this.world = world;
        this.strength = 5;
        this.initiative = 4;
        world.generateCoordinates(this);
        world.addOrganism(this);
    }

    public void setDirection(int dir) { this.direction = dir; this.didMove = true; }

    @Override
    public void action() {
        age++;
        if (didMove && direction >= 0) {
            int nx = x, ny = y;
            switch (direction) {
                case DIR_UP:    ny--; break;
                case DIR_DOWN:  ny++; break;
                case DIR_LEFT:  nx--; break;
                case DIR_RIGHT: nx++; break;
            }
            if (inBounds(nx, ny)) {
                if (world.isOccupied(ny, nx)) {
                    Organizm target = world.getAt(ny, nx);
                    if (!target.didReturnAttack(this)) target.collision(this);
                } else {
                    world.moveOrganism(this, nx, ny);
                }
            }
            didMove = false;
            direction = -1;
        }
        tickShield();
    }

    private void tickShield() {
        if (shieldActive) {
            shieldTurns++;
            if (shieldTurns >= 5) {
                shieldActive = false;
                shieldCooldown = true;
                shieldTurns = 0;
                world.addLog("Tarcza Alzura wygasła. Odnowa: 5 tur.");
            }
        } else if (shieldCooldown) {
            cooldownTurns++;
            if (cooldownTurns >= 5) {
                shieldCooldown = false;
                cooldownTurns = 0;
                canActivate = true;
                world.addLog("Tarcza Alzura gotowa do aktywacji!");
            }
        }
    }

    public void activateShield() {
        if (canActivate && !shieldActive) {
            shieldActive = true;
            canActivate = false;
            shieldTurns = 0;
            world.addLog("Człowiek aktywował Tarczę Alzura!");
        }
    }

    @Override
    public void collision(Organizm attacker) {
        if (shieldActive) {
            world.addLog("Tarcza Alzura odrzuciła " + attacker.getNameWhenDead() + "!");
            int[] pos = freeNeighborFor(attacker);
            if (pos != null) {
                world.setAt(attacker.getY(), attacker.getX(), null);
                attacker.setX(pos[0]); attacker.setY(pos[1]);
                world.setAt(pos[1], pos[0], attacker);
            }
        } else {
            if (this.strength > attacker.getStrength()) {
                attacker.isDead = true;
                world.setAt(attacker.getY(), attacker.getX(), null);
                world.addLog("Człowiek pokonał " + attacker.getNameWhenDead());
            } else {
                world.setAt(attacker.getY(), attacker.getX(), null);
                attacker.setX(this.x); attacker.setY(this.y);
                world.setAt(this.y, this.x, attacker);
                this.isDead = true;
                world.addLog(attacker.getNameWhenWon() + " pokonało Człowieka!");
            }
        }
    }

    private int[] freeNeighborFor(Organizm org) {
        int[][] dirs = {{0,-1},{0,1},{-1,0},{1,0}};
        for (int[] d : dirs) {
            int nx = org.getX() + d[0], ny = org.getY() + d[1];
            if (inBounds(nx, ny) && !world.isOccupied(ny, nx)) return new int[]{nx, ny};
        }
        return null;
    }

    public boolean isShieldActive()   { return shieldActive; }
    public boolean isShieldCooldown() { return shieldCooldown; }
    public boolean canActivate()       { return canActivate; }
    public int getShieldTurnsLeft()    { return 5 - shieldTurns; }
    public int getCooldownTurnsLeft()  { return 5 - cooldownTurns; }

    @Override
    public Color getColor() {
        if (shieldActive) return new Color(0, 170, 255);
        return new Color(30, 80, 220);
    }

    @Override public char getSymbol() { return '@'; }
    @Override public String getNameWhenDead() { return "Człowieka"; }
    @Override public String getNameWhenWon()  { return "Człowiek"; }
    @Override public Organizm createOffspring(int x, int y) { return null; }

    @Override
    public String getSaveString() {
        return super.getSaveString()
            + " " + (shieldActive ? 1 : 0)
            + " " + shieldTurns
            + " " + (shieldCooldown ? 1 : 0)
            + " " + cooldownTurns
            + " " + (canActivate ? 1 : 0);
    }
}
