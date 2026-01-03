<section id="login-section">
    <h3>Logowanie</h3>
    <?php if (isset($view_data['message'])): ?>
        <p class="<?= $view_data['message']['status'] ?>"><?= $view_data['message']['msg'] ?></p>
    <?php endif; ?>

    <form action="index.php?action=login" method="POST">
        <label>Login: <input type="text" name="login" required></label><br>
        <label>Hasło: <input type="password" name="pass" required></label><br>
        <button type="submit" name="submit_login" class="primary_btn">Zaloguj</button>
    </form>
</section>