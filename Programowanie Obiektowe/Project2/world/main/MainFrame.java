package main;
import world.World;
import world.WorldPanel;
import Organizmy.Organizm.Organizm;
import Organizmy.Animals.Wolf.Wolf;
import Organizmy.Animals.Sheep.Sheep;
import Organizmy.Animals.Fox.Fox;
import Organizmy.Animals.Turtle.Turtle;
import Organizmy.Animals.Human.Human;
import Organizmy.Animals.Antelope.Antelope;
import Organizmy.Plants.Grass.Grass;
import Organizmy.Plants.Milkweed.Milkweed;
import Organizmy.Plants.Guarana.Guarana;
import Organizmy.Plants.NightshadeBerries.NightshadeBerries;
import Organizmy.Plants.SosnowskiHogweed.SosnowskiHogweed;
import javax.swing.*;
import javax.swing.border.*;  
import java.awt.*;
import java.awt.event.*;
import java.io.File;

public class MainFrame extends JFrame {
    private World world;
    private WorldPanel worldPanel;
    private JTextArea logArea;
    private JLabel statusLabel;
    private JButton shieldBtn;
    private JButton nextTurnBtn;

    private static final int W = 10, H = 10;

    public MainFrame() {
        world = buildNewWorld();
        initUI();
        updateUI();
    }


    private World buildNewWorld() {
        World w = new World(W, H);
        new Wolf(w); new Wolf(w);
        new Sheep(w); new Sheep(w); new Sheep(w);
        new Fox(w); new Fox(w); new Fox(w);
        new Turtle(w); new Turtle(w);
        new Antelope(w); new Antelope(w); new Antelope(w);
        new Grass(w); new Grass(w); new Grass(w); new Grass(w);
        new Milkweed(w); new Milkweed(w);
        new Guarana(w); new Guarana(w);
        new NightshadeBerries(w);
        new SosnowskiHogweed(w); new SosnowskiHogweed(w);
        new Human(w);
        return w;
    }


    private void initUI() {
        setTitle("Wirtualny Świat – Paweł Lipiak s208448");
        setDefaultCloseOperation(EXIT_ON_CLOSE);
        setLayout(new BorderLayout(4, 4));
        getRootPane().setBorder(BorderFactory.createEmptyBorder(4, 4, 4, 4));
        getContentPane().setBackground(new Color(20, 30, 20));

        buildMenu();
        buildNorthPanel();   
        buildCenterPanel(); 
        buildEastPanel();    
        buildSouthPanel();   

        setupKeyBindings();

        pack();
        setLocationRelativeTo(null);
        setResizable(true);
    }

    private void buildMenu() {
        JMenuBar mb = new JMenuBar();
        JMenu file = new JMenu("Plik");
        JMenuItem save = new JMenuItem("Zapisz świat…");
        JMenuItem load = new JMenuItem("Wczytaj świat…");
        JMenuItem exit = new JMenuItem("Wyjście");
        save.addActionListener(e -> saveWorld());
        load.addActionListener(e -> loadWorld());
        exit.addActionListener(e -> System.exit(0));
        file.add(save); file.add(load); file.addSeparator(); file.add(exit);
        mb.add(file);
        setJMenuBar(mb);
    }

    private void buildNorthPanel() {
        JPanel p = new JPanel(new FlowLayout(FlowLayout.LEFT, 6, 4));
        p.setBackground(new Color(30, 45, 30));
        p.setBorder(new TitledBorder(
            BorderFactory.createLineBorder(new Color(80,120,80)),
            "Legenda", TitledBorder.LEFT, TitledBorder.TOP,
            new Font("SansSerif", Font.BOLD, 11), new Color(180,220,180)));

        Object[][] legend = {
            {'@', "Człowiek",            new Color(30,  80, 220)},
            {'W', "Wilk",                new Color(100, 100, 110)},
            {'S', "Owca",                new Color(230, 230, 230)},
            {'F', "Lis",                 new Color(220, 120,  20)},
            {'T', "Żółw",               new Color( 30, 140,  30)},
            {'A', "Antylopa",            new Color(180, 140,  70)},
            {'C', "CyberOwca",           new Color(  0, 200, 200)},
            {'G', "Trawa",               new Color( 80, 190,  80)},
            {'M', "Mlecz",               new Color(140, 210, 140)},
            {'U', "Guarana",             new Color(255, 220,   0)},
            {'B', "Wilcze Jagody",       new Color( 90,  10, 130)},
            {'H', "Barszcz Sosnowskiego",new Color(139,  69,  19)},
        };
        for (Object[] row : legend) {
            char sym = (char) row[0];
            String name = (String) row[1];
            Color c = (Color) row[2];

            JLabel lbl = new JLabel(" " + sym + " " + name + " ");
            lbl.setFont(new Font("Monospaced", Font.BOLD, 11));
            lbl.setOpaque(true);
            lbl.setBackground(c);
            float lum = (c.getRed()*0.299f + c.getGreen()*0.587f + c.getBlue()*0.114f)/255f;
            lbl.setForeground(lum > 0.4f ? Color.BLACK : Color.WHITE);
            lbl.setBorder(BorderFactory.createEmptyBorder(2, 3, 2, 3));
            p.add(lbl);
        }
        add(p, BorderLayout.NORTH);
    }

    private void buildCenterPanel() {
        worldPanel = new WorldPanel(world, this);
        JScrollPane sp = new JScrollPane(worldPanel);
        sp.setBorder(BorderFactory.createLineBorder(new Color(70,110,70), 2));
        sp.getViewport().setBackground(new Color(25, 40, 25));
        add(sp, BorderLayout.CENTER);
    }

    private void buildEastPanel() {
        logArea = new JTextArea(30, 32);
        logArea.setEditable(false);
        logArea.setFont(new Font("Monospaced", Font.PLAIN, 11));
        logArea.setBackground(new Color(18, 25, 18));
        logArea.setForeground(new Color(130, 220, 130));
        logArea.setCaretColor(Color.GREEN);
        logArea.setLineWrap(true);
        logArea.setWrapStyleWord(true);
        JScrollPane sp = new JScrollPane(logArea);
        sp.setBorder(new TitledBorder(
            BorderFactory.createLineBorder(new Color(80,120,80)),
            "Dziennik zdarzeń", TitledBorder.LEFT, TitledBorder.TOP,
            new Font("SansSerif", Font.BOLD, 11), new Color(180,220,180)));
        sp.setPreferredSize(new Dimension(280, 0));
        add(sp, BorderLayout.EAST);
    }

    private void buildSouthPanel() {
        JPanel south = new JPanel(new BorderLayout(4, 4));
        south.setBackground(new Color(25, 40, 25));
        south.setBorder(BorderFactory.createEmptyBorder(4, 0, 0, 0));

        JPanel btnRow = new JPanel(new FlowLayout(FlowLayout.LEFT, 8, 4));
        btnRow.setBackground(new Color(25, 40, 25));

        nextTurnBtn = styledButton("▶  Następna tura  (N)", new Color(50, 130, 50));
        nextTurnBtn.addActionListener(e -> doNextTurn());
        btnRow.add(nextTurnBtn);

        shieldBtn = styledButton("🛡  Aktywuj Tarczę Alzura  (X)", new Color(30, 90, 180));
        shieldBtn.addActionListener(e -> activateShield());
        btnRow.add(shieldBtn);

        south.add(btnRow, BorderLayout.NORTH);

        // Status bar
        statusLabel = new JLabel(" Tura 0  |  Strzałki = ruch Człowieka  |  N = tura  |  X = Tarcza Alzura  |  Kliknij puste pole = dodaj organizm");
        statusLabel.setFont(new Font("SansSerif", Font.PLAIN, 11));
        statusLabel.setForeground(new Color(160, 210, 160));
        statusLabel.setBorder(BorderFactory.createEmptyBorder(2, 6, 2, 6));
        south.add(statusLabel, BorderLayout.SOUTH);

        add(south, BorderLayout.SOUTH);
    }

    private JButton styledButton(String text, Color bg) {
        JButton b = new JButton(text);
        b.setBackground(bg);
        b.setForeground(Color.WHITE);
        b.setFocusPainted(false);
        b.setBorder(BorderFactory.createCompoundBorder(
            BorderFactory.createLineBorder(bg.brighter(), 1),
            BorderFactory.createEmptyBorder(6, 14, 6, 14)));
        b.setFont(new Font("SansSerif", Font.BOLD, 12));
        b.setCursor(Cursor.getPredefinedCursor(Cursor.HAND_CURSOR));
        b.addMouseListener(new MouseAdapter() {
            @Override public void mouseEntered(MouseEvent e) { b.setBackground(bg.brighter()); }
            @Override public void mouseExited (MouseEvent e) { b.setBackground(bg); }
        });
        return b;
    }

    private void setupKeyBindings() {
        KeyboardFocusManager.getCurrentKeyboardFocusManager().addKeyEventDispatcher(e -> {
            if (e.getID() != KeyEvent.KEY_PRESSED) return false;
            Human h = world.getHuman();
            switch (e.getKeyCode()) {
                case KeyEvent.VK_UP:    if (h != null) h.setDirection(0); return true;
                case KeyEvent.VK_DOWN:  if (h != null) h.setDirection(1); return true;
                case KeyEvent.VK_LEFT:  if (h != null) h.setDirection(2); return true;
                case KeyEvent.VK_RIGHT: if (h != null) h.setDirection(3); return true;
                case KeyEvent.VK_N:     doNextTurn(); return true;
                case KeyEvent.VK_X:     activateShield(); return true;
            }
            return false;
        });
    }

    // ---- Actions ----

    private void doNextTurn() {
        world.doTurn();
        updateUI();
    }

    private void activateShield() {
        Human h = world.getHuman();
        if (h != null) {
            if (h.canActivate()) {
                h.activateShield();
                updateUI();
            } else {
                showStatus("Tarcza Alzura nie jest jeszcze dostępna!");
            }
        }
    }

    public void onCellClicked(int col, int row) {
        if (!world.isOccupied(row, col)) {
            showAddOrganismDialog(col, row);
        }
    }

    private void showAddOrganismDialog(int x, int y) {
        String[] opts = {
            "Wilk", "Owca", "Lis", "Żółw", "Antylopa", "CyberOwca", "Człowiek",
            "Trawa", "Mlecz", "Guarana", "Wilcze Jagody", "Barszcz Sosnowskiego"
        };
        String choice = (String) JOptionPane.showInputDialog(
            this,
            "Wybierz organizm do dodania na polu [" + x + ", " + y + "]:",
            "Dodaj organizm",
            JOptionPane.QUESTION_MESSAGE, null, opts, opts[0]);
        if (choice == null) return;

        switch (choice) {
            case "Człowiek":              new Human(world,x,y);              break;
            case "Wilk":                  new Wolf(world, x, y);              break;
            case "Owca":                  new Sheep(world, x, y);             break;
            case "Lis":                   new Fox(world, x, y);               break;
            case "Żółw":                  new Turtle(world, x, y);            break;
            case "Antylopa":              new Antelope(world, x, y);          break;
            case "Trawa":                 new Grass(world, x, y);             break;
            case "Mlecz":                 new Milkweed(world, x, y);          break;
            case "Guarana":               new Guarana(world, x, y);           break;
            case "Wilcze Jagody":         new NightshadeBerries(world, x, y); break;
            case "Barszcz Sosnowskiego":  new SosnowskiHogweed(world, x, y);  break;
        }
        updateUI();
    }


    private void saveWorld() {
        JFileChooser fc = new JFileChooser();
        fc.setDialogTitle("Zapisz świat");
        fc.setSelectedFile(new File("swiat.txt"));
        if (fc.showSaveDialog(this) == JFileChooser.APPROVE_OPTION) {
            try {
                world.save(fc.getSelectedFile().getAbsolutePath());
                JOptionPane.showMessageDialog(this, "Świat zapisany pomyślnie!", "Sukces", JOptionPane.INFORMATION_MESSAGE);
            } catch (Exception ex) {
                JOptionPane.showMessageDialog(this, "Błąd zapisu: " + ex.getMessage(), "Błąd", JOptionPane.ERROR_MESSAGE);
            }
        }
    }

    private void loadWorld() {
        JFileChooser fc = new JFileChooser();
        fc.setDialogTitle("Wczytaj świat");
        if (fc.showOpenDialog(this) == JFileChooser.APPROVE_OPTION) {
            try {
                World loaded = World.load(fc.getSelectedFile().getAbsolutePath());
                world = loaded;
                worldPanel.setWorld(world);
                logArea.setText("");
                updateUI();
                JOptionPane.showMessageDialog(this, "Świat wczytany pomyślnie!", "Sukces", JOptionPane.INFORMATION_MESSAGE);
            } catch (Exception ex) {
                JOptionPane.showMessageDialog(this, "Błąd wczytywania: " + ex.getMessage(), "Błąd", JOptionPane.ERROR_MESSAGE);
            }
        }
    }


    private void updateUI() {
        worldPanel.repaint();

        if (!world.getLogs().isEmpty()) {
            logArea.append("\n── Tura " + world.getTurn() + " ──\n");
            for (String log : world.getLogs()) logArea.append("• " + log + "\n");
            logArea.setCaretPosition(logArea.getDocument().getLength());
        }

        Human h = world.getHuman();
        String status;
        if (h == null) {
            status = " Tura " + world.getTurn() + "  |  Człowiek nie żyje. Dodaj nowego klikając na puste pole.";
            shieldBtn.setEnabled(false);
            shieldBtn.setText("🛡  Tarcza Alzura niedostępna");
        } else {
            String shieldInfo;
            if (h.isShieldActive()) {
                shieldInfo = "🛡 TARCZA AKTYWNA (" + h.getShieldTurnsLeft() + " tur)";
                shieldBtn.setEnabled(false);
                shieldBtn.setText("🛡  Tarcza aktywna (" + h.getShieldTurnsLeft() + " tur)");
                shieldBtn.setBackground(new Color(0, 140, 220));
            } else if (h.isShieldCooldown()) {
                shieldInfo = "⏳ Tarcza w odnowie (" + h.getCooldownTurnsLeft() + " tur)";
                shieldBtn.setEnabled(false);
                shieldBtn.setText("⏳  Odnowa tarczy (" + h.getCooldownTurnsLeft() + " tur)");
                shieldBtn.setBackground(new Color(80, 80, 80));
            } else {
                shieldInfo = "🛡 Tarcza gotowa";
                shieldBtn.setEnabled(true);
                shieldBtn.setText("🛡  Aktywuj Tarczę Alzura  (X)");
                shieldBtn.setBackground(new Color(30, 90, 180));
            }
            status = " Tura " + world.getTurn()
                + "  |  Siła: " + h.getStrength()
                + "  |  " + shieldInfo
                + "  |  Organizmów: " + world.getOrganisms().size();
        }
        statusLabel.setText(status);
    }

    private void showStatus(String msg) {
        statusLabel.setText(" " + msg);
    }
}
