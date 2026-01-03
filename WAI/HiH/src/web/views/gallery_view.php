<section id="gallery-dynamic">
    <h3>Galeria Społeczności</h3>

    <?php include 'views/cart_partial.php'; ?>

    <form action="index.php?action=save_selected" method="POST">
        
        <div class="gallery-grid">
            <?php if (empty($view_data['images'])): ?>
                <p>Brak zdjęć w galerii.</p>
            <?php else: ?>
                <?php foreach ($view_data['images'] as $img): ?>
                    <div class="gallery-item">
                        <a href="public/images/<?= $img['filename'] ?>" ... >
                            <img src="public/images/thumb_<?= $img['filename'] ?>" ... >
                        </a>
                        <p>
                            <strong><?= $img['title'] ?></strong>
                            <?php if (isset($img['privacy']) && $img['privacy'] === 'private'): ?>
                                <br><span style="color: #ff6b6b; font-size: 0.8em;">(PRYWATNE)</span> <?php endif; ?>
                            <br>Autor: <?= $img['author'] ?>
                        </p>
                        <label style="background: #222; padding: 5px; display: block; margin-top: 5px;">
                            <input type="checkbox" name="selected_images[]" value="<?= $img['id'] ?>"
                            <?php 
                                [cite_start]// Sprawdzenie czy zdjęcie jest już w sesji (zaznaczamy je) [cite: 121]
                                if (isset($_SESSION['saved_photos'][$img['id']])) echo 'checked'; 
                            ?>> 
                            Zapamiętaj
                        </label>
                    </div>
                <?php endforeach; ?>
            <?php endif; ?>
        </div>
        
        <div style="margin-top: 20px; text-align: center;">
            <button type="submit" class="primary_btn">Zapamiętaj wybrane</button> </div>

    </form>

    <div class="pagination" style="margin-top: 30px;">
        <?php for ($i = 1; $i <= $view_data['pages']; $i++): ?>
            <a href="index.php?action=gallery&page=<?= $i ?>" class="<?= $i == $view_data['current'] ? 'active' : '' ?>">
                <?= $i ?>
            </a>
        <?php endfor; ?>
    </div>
</section>