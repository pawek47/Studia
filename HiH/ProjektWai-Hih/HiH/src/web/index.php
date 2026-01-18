<?php
require_once __DIR__ . '/vendor/autoload.php';
require_once 'business.php';
session_start(); 

$action = $_GET['action'] ?? 'home';
$view_data = [];

switch ($action) {
    case 'upload':
        if ($_SERVER['REQUEST_METHOD'] === 'POST' && isset($_POST['submit_upload'])) {
            $view_data['message'] = process_upload($_FILES, $_POST);
        }
        $view = 'views/upload_view.php';
        break;

    case 'gallery':
        $page = isset($_GET['page']) ? (int)$_GET['page'] : 1;
        $gallery_data = get_gallery_images($page);
        $view_data = array_merge($view_data, $gallery_data);
        $view = 'views/gallery_view.php';
        break;
        
    case 'register':
        if ($_SERVER['REQUEST_METHOD'] === 'POST' && isset($_POST['submit_register'])) {
            $view_data['message'] = register_user($_POST, $_FILES);
        }
        $view = 'views/register_view.php';
        break;

    case 'login':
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
        session_destroy();
        header("Location: index.php?action=login");
        exit;
        break;

    case 'saved':
        $view_data['saved'] = get_saved_photos();
        $view = 'views/saved_view.php';
        break;

    case 'save_selected':
        if ($_SERVER['REQUEST_METHOD'] === 'POST' && isset($_POST['selected_images'])) {
            save_selected_photos($_POST['selected_images']);
        }
        header("Location: index.php?action=gallery");
        exit;
        break;

    case 'cart_action':
        if ($_SERVER['REQUEST_METHOD'] === 'POST') {
            if (isset($_POST['qty']) && is_array($_POST['qty'])) {
                update_saved_quantities($_POST['qty']);
            }

            if (isset($_POST['do_remove']) && isset($_POST['remove_ids'])) {
                remove_selected_photos($_POST['remove_ids']);
            }
            
        }
        header("Location: index.php?action=saved");
        exit;
        break;

    case 'search':
        $view = 'views/search_view.php';
        break;

    case 'search_ajax':
        $query = $_GET['query'] ?? '';
        $results = search_photos($query);
        
        if (empty($results)) {
            echo "<p>Brak wyników.</p>";
        } else {
            foreach ($results as $img) {
                echo '<div class="gallery-item" style="display:inline-block; margin:5px; vertical-align: top; width: 120px; text-align: center;">';
                echo '<img src="public/images/thumb_' . $img['filename'] . '" style="width:100px; height: auto;">';
                echo '<p style="font-size: 0.8em; margin-top: 5px;">' . $img['title'] . '</p>';
                echo '</div>';
            }
        }
        exit; 
        break;

    default:
        $view = 'views/upload_view.php';
        break;
}

include 'views/header.php';
if (file_exists($view)) {
    include $view;
} else {
    echo "Błąd: Widok $view nie istnieje.";
}
include 'views/footer.php';
?>