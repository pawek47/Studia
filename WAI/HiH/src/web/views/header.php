<!doctype html>
<html lang="pl">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Strefa Fana</title>
    <link rel="stylesheet" href="public/styling.css" />
    <link rel="stylesheet" href="https://code.jquery.com/ui/1.13.2/themes/base/jquery-ui.css">
</head>
<body>
    <a id="top"></a>
    <header>
        <h1>Dołącz do nas</h1>
    </header>

    <nav>
        <ul class="main-menu">
            <li><a href="index.php?action=upload">Prześlij zdjęcie</a></li>
            <li><a href="index.php?action=gallery">Galeria</a></li>
            <li><a href="index.php?action=search">Szukaj (AJAX)</a></li>
            
            <?php if (isset($_SESSION['user_id'])): ?>
                <li style="margin-left: auto; display: flex; align-items: center; color: white;">
                    <?php if(isset($_SESSION['user_avatar']) && $_SESSION['user_avatar'] !== 'default.png'): ?>
                        <img src="public/ProfilesFoto/<?= $_SESSION['user_avatar'] ?>" 
                             alt="Avatar" 
                             style="width:30px; height:30px; border-radius:50%; margin-right: 10px; object-fit: cover;">
                    <?php endif; ?>
                    Witaj, <?= htmlspecialchars($_SESSION['user_login']) ?>!
                </li>
                <li><a href="index.php?action=logout" style="color: #ff6b6b;">Wyloguj</a></li>
            <?php else: ?>
                <li class="dropdown">
                    <a href="#" class="active">Konto &#9662;</a>
                    <ul class="submenu">
                        <li><a href="index.php?action=login">Zaloguj</a></li>
                        <li><a href="index.php?action=register">Zarejestruj</a></li>
                    </ul>
                </li>
            <?php endif; ?>
        </ul>
    </nav>