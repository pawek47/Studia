<div class="cart-info" style="margin-bottom: 20px; padding: 10px; background: #333; border: 1px solid #1fd7e8; border-radius: 5px; display: inline-block;">
    <?php
    $count = isset($_SESSION['saved_photos']) ? count($_SESSION['saved_photos']) : 0;
    ?>
    <span>Zapamiętane zdjęcia: <strong><?= $count ?></strong></span>
    <a href="index.php?action=saved" class="primary_btn" style="margin-left: 10px; font-size: 0.8em; text-decoration: none;">Przejdź do schowka</a>
</div>