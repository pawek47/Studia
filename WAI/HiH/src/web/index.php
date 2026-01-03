<?php
// index.php
require_once 'business.php'; // Dołączenie logiki
session_start(); // Start sesji musi być na samym początku

$action = $_GET['action'] ?? 'home';
$view_data = [];

switch ($action) {
    case 'upload':
        // Obsługa formularza wysyłania zdjęcia
        if ($_SERVER['REQUEST_METHOD'] === 'POST' && isset($_POST['submit_upload'])) {
            $view_data['message'] = process_upload($_FILES, $_POST);
        }
        $view = 'views/upload_view.php';
        break;

    case 'gallery':
        // Obsługa galerii
        $page = isset($_GET['page']) ? (int)$_GET['page'] : 1;
        $gallery_data = get_gallery_images($page);
        $view_data = array_merge($view_data, $gallery_data);
        $view = 'views/gallery_view.php';
        break;
        
    case 'register':
        // Obsługa rejestracji
        if ($_SERVER['REQUEST_METHOD'] === 'POST' && isset($_POST['submit_register'])) {
            $view_data['message'] = register_user($_POST, $_FILES);
        }
        $view = 'views/register_view.php';
        break;

    case 'login':
        // Obsługa logowania
        if (isset($_SESSION['user_id'])) {
            header("Location: index.php?action=upload");
            exit;
        }
        if ($_SERVER['REQUEST_METHOD'] === 'POST' && isset($_POST['submit_login'])) {
            $result = login_user($_POST['login'], $_POST['pass']);
            if ($result['status'] == 'ok') {
                header("Location: index.php?action=upload");
                exit;
            } else {
                $view_data['message'] = $result;
            }
        }
        $view = 'views/login_view.php';
        break;

    case 'logout':
        // Wylogowanie
        session_destroy();
        header("Location: index.php?action=login");
        exit;
        break;
    case 'saved':
        // Widok zapamiętanych zdjęć
        $view_data['saved'] = get_saved_photos();
        $view = 'views/saved_view.php';
        break;

    case 'save_selected':
        // Obsługa formularza z galerii (dodawanie do koszyka)
        if ($_SERVER['REQUEST_METHOD'] === 'POST' && isset($_POST['selected_images'])) {
            save_selected_photos($_POST['selected_images']);
        }
        // Po zapisaniu wracamy do galerii
        header("Location: index.php?action=gallery");
        exit;
        break;

    case 'remove_selected':
        // Obsługa usuwania z podstrony zapamiętanych
        if ($_SERVER['REQUEST_METHOD'] === 'POST' && isset($_POST['remove_ids'])) {
            remove_selected_photos($_POST['remove_ids']);
        }
        header("Location: index.php?action=saved");
        exit;
        break;
        case 'search':
        // Wyświetla stronę wyszukiwarki
        $view = 'views/search_view.php';
        break;

    case 'search_ajax':
        // Obsługuje zapytanie w tle (bez header/footer!)
        $query = $_GET['query'] ?? '';
        $results = search_photos($query);
        
        // Generowanie HTML fragmentu [cite: 144]
        if (empty($results)) {
            echo "<p>Brak wyników.</p>";
        } else {
            foreach ($results as $img) {
                echo '<div class="gallery-item" style="display:inline-block; margin:5px;">';
                echo '<img src="public/images/thumb_' . $img['filename'] . '" style="width:100px;">';
                echo '<p>' . $img['title'] . '</p>';
                echo '</div>';
            }
        }
        exit; // Kończymy tutaj, żeby nie dołączać stopki
        break;
    default:
        // Domyślny widok (strona główna / upload)
        $view = 'views/upload_view.php';
        break;
}

// Składanie widoku
include 'views/header.php';
if (file_exists($view)) {
    include $view;
} else {
    echo "Błąd: Widok $view nie istnieje.";
}
include 'views/footer.php';
?>