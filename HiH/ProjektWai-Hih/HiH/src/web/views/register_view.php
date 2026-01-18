<section id="register-section">
    <h3>Rejestracja</h3>
    <?php if (isset($view_data['message'])): ?>
        <p class="<?= $view_data['message']['status'] ?>"><?= $view_data['message']['msg'] ?></p>
    <?php endif; ?>

    <form action="index.php?action=register" method="POST" enctype="multipart/form-data">
        <label>Email: <input type="email" name="email" required></label><br>
        <label>Login: <input type="text" name="login" required></label><br>
        <label>Hasło: <input type="password" name="pass" required></label><br>
        <label>Powtórz hasło: <input type="password" name="pass2" required></label><br>
        <label>Zdjęcie profilowe: <input type="file" name="avatar" required accept="image/png, image/jpeg"></label><br>
        <button type="submit" name="submit_register" class="primary_btn">Zarejestruj</button>
    </form>
</section>