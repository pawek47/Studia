<main>
    <section id="upload-section"> 
        <h3>Prześlij zdjęcie</h3>
        
        <?php if (isset($view_data['message'])): ?>
            <div class="<?= $view_data['message']['status'] == 'ok' ? 'success' : 'error' ?>">
                <?php 
                if (is_array($view_data['message']['msgs'] ?? null)) {
                    foreach($view_data['message']['msgs'] as $msg) echo "<p>$msg</p>";
                } else {
                    echo "<p>" . ($view_data['message']['msg'] ?? '') . "</p>";
                }
                ?>
            </div>
        <?php endif; ?>

        <form action="index.php?action=upload" method="POST" enctype="multipart/form-data">
            <label for="title">Tytuł zdjęcia:</label>
            <input type="text" id="title" name="title" required placeholder="Tytuł"><br>

            <?php if (isset($_SESSION['user_id'])): ?>
                <p>Autor: <strong><?= htmlspecialchars($_SESSION['user_login']) ?></strong> (ty)</p>
                
                <fieldset style="border: 1px solid #444; padding: 10px; margin: 10px 0;">
                    <legend>Widoczność zdjęcia:</legend>
                    <label><input type="radio" name="privacy" value="public" checked> Publiczne</label>
                    <label><input type="radio" name="privacy" value="private"> Prywatne</label>
                </fieldset>

            <?php else: ?>
                <label for="author">Autor:</label>
                <input type="text" id="author" name="author" required placeholder="Twój nick"><br>
            <?php endif; ?>

            <label for="watermark">Znak wodny:</label>
            <input type="text" id="watermark" name="watermark" required><br>

            <label for="image">Plik (max 1MB):</label>
            <input type="file" id="image" name="image" required accept="image/png, image/jpeg"><br><br>

            <button type="submit" name="submit_upload" class="primary_btn">Wyślij</button>
        </form>
    </section>
</main>