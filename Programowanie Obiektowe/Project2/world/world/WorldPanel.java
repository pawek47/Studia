package world;
import Organizmy.Organizm.Organizm;
import main.MainFrame; 
import javax.swing.*;
import java.awt.*;
import java.awt.event.*;

public class WorldPanel extends JPanel {
    private static final int CELL = 34;
    private World world;
    private final MainFrame mainFrame;

    public WorldPanel(World world, MainFrame mainFrame) {
        this.world = world;
        this.mainFrame = mainFrame;
        updateSize();
        setBackground(new Color(25, 40, 25));
        addMouseListener(new MouseAdapter() {
            @Override
            public void mouseClicked(MouseEvent e) {
                int col = e.getX() / CELL;
                int row = e.getY() / CELL;
                if (col >= 0 && col < world.getWidth() && row >= 0 && row < world.getHeight()) {
                    mainFrame.onCellClicked(col, row);
                }
            }
        });
    }

    public void setWorld(World w) {
        this.world = w;
        updateSize();
    }

    private void updateSize() {
        setPreferredSize(new Dimension(world.getWidth() * CELL, world.getHeight() * CELL));
    }

    @Override
    protected void paintComponent(Graphics g) {
        super.paintComponent(g);
        Graphics2D g2 = (Graphics2D) g;
        g2.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);
        g2.setRenderingHint(RenderingHints.KEY_TEXT_ANTIALIASING, RenderingHints.VALUE_TEXT_ANTIALIAS_ON);

        Organizm[][] grid = world.getGrid();

        for (int row = 0; row < world.getHeight(); row++) {
            for (int col = 0; col < world.getWidth(); col++) {
                int px = col * CELL;
                int py = row * CELL;

                g2.setColor(new Color(35, 55, 35));
                g2.fillRect(px, py, CELL, CELL);
                g2.setColor(new Color(50, 75, 50));
                g2.drawRect(px, py, CELL - 1, CELL - 1);

                Organizm org = grid[row][col];
                if (org != null) {
                    drawOrganism(g2, org, px, py);
                }
            }
        }
    }

 private void drawOrganism(Graphics2D g2, Organizm org, int px, int py) {
    g2.setColor(org.getColor());
    g2.fillRect(px + 1, py + 1, CELL - 2, CELL - 2);

    g2.setColor(Color.BLACK);
    g2.setFont(new Font("Monospaced", Font.BOLD, 15));
    FontMetrics fm = g2.getFontMetrics();
    String sym = String.valueOf(org.getSymbol());
    g2.drawString(sym,
        px + (CELL - fm.stringWidth(sym)) / 2,
        py + (CELL - fm.getHeight()) / 2 + fm.getAscent());
}
}
