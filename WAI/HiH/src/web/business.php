<?php
// business.php

function get_db() {
    try {
        $client = new MongoDB\Client("mongodb://localhost:27017");
        return $client->selectDatabase('strefa_fana');
    } catch (Exception $e) {
        return null; 
    }
}

// Funkcja pomocnicza do miniatur (Reużywalność kodu - Kat. II B)
function create_thumbnail($src_path, $dest_path, $mime, $width, $height) {
    if ($mime == 'image/jpeg') $src_img = imagecreatefromjpeg($src_path);
    elseif ($mime == 'image/png') $src_img = imagecreatefrompng($src_path);
    else return false;

    $thumb_img = imagecreatetruecolor($width, $height);
    imagecopyresampled($thumb_img, $src_img, 0, 0, 0, 0, $width, $height, imagesx($src_img), imagesy($src_img));
    
    if ($mime == 'image/jpeg') imagejpeg($thumb_img, $dest_path, 80);
    else imagepng($thumb_img, $dest_path);

    imagedestroy($src_img);
    imagedestroy($thumb_img);
    return true;
}

function process_upload($files, $post) {
    // ... (walidacja rozmiaru i typu bez zmian) ...
    $upload_dir = 'public/images/';
    $allowed_types = ['image/jpeg', 'image/png'];
    $max_size = 1 * 1024 * 1024; 
    $messages = [];

    if ($files['image']['size'] > $max_size) $messages[] = "Plik jest za duży (max 1MB).";
    
    $finfo = finfo_open(FILEINFO_MIME_TYPE);
    $mime = finfo_file($finfo, $files['image']['tmp_name']);
    if (!in_array($mime, $allowed_types)) $messages[] = "Niedozwolony format.";

    if (!empty($messages)) return ['status' => 'error', 'msgs' => $messages];

    // ... (generowanie nazw i plików bez zmian) ...
    $ext = pathinfo($files['image']['name'], PATHINFO_EXTENSION);
    $filename = uniqid('img_') . '.' . $ext;
    $target_file = $upload_dir . $filename;
    $thumb_file = $upload_dir . 'thumb_' . $filename;
    $watermark_text = $post['watermark'] ?? 'Strefa Fana';

    create_thumbnail($files['image']['tmp_name'], $thumb_file, $mime, 200, 125);

    if ($mime == 'image/jpeg') $src_img = imagecreatefromjpeg($files['image']['tmp_name']);
    else $src_img = imagecreatefrompng($files['image']['tmp_name']);
    
    $color = imagecolorallocate($src_img, 255, 255, 255);
    imagestring($src_img, 5, 10, 10, $watermark_text, $color);
    
    if ($mime == 'image/jpeg') imagejpeg($src_img, $target_file, 90);
    else imagepng($src_img, $target_file);
    imagedestroy($src_img);

    // ZAPIS DO BAZY (Nowa logika III.A)
    $db = get_db();
    if ($db) {
        $photo_data = [
            'filename' => $filename,
            'title' => htmlspecialchars($post['title']),
            'upload_date' => new MongoDB\BSON\UTCDateTime()
        ];

        if (isset($_SESSION['user_id'])) {
            // Jeśli zalogowany:
            $photo_data['author'] = $_SESSION['user_login']; // Login z sesji [cite: 132]
            $photo_data['user_id'] = $_SESSION['user_id'];   // ID do sprawdzania uprawnień
            // Pobieramy status z formularza (public/private) [cite: 132]
            $photo_data['privacy'] = (isset($post['privacy']) && $post['privacy'] === 'private') ? 'private' : 'public';
        } else {
            // Jeśli anonim:
            $photo_data['author'] = htmlspecialchars($post['author']);
            $photo_data['user_id'] = null;
            $photo_data['privacy'] = 'public'; // Automatycznie publiczne [cite: 138]
        }

        $db->photos->insertOne($photo_data);
    }

    return ['status' => 'ok', 'msg' => "Zdjęcie przesłane!"];
}
function search_photos($query) {
    $db = get_db();
    if (!$db || empty($query)) return [];

    // Szukamy po tytule (case-insensitive regex)
    // Uwzględniamy też prywatność (nie można wyszukać cudzych prywatnych zdjęć!)
    $filter = [
        'title' => ['$regex' => $query, '$options' => 'i'],
        '$or' => [
            ['privacy' => 'public'],
            ['privacy' => 'private', 'user_id' => isset($_SESSION['user_id']) ? $_SESSION['user_id'] : 'brak']
        ]
    ];

    $cursor = $db->photos->find($filter, ['limit' => 10]); // Max 10 wyników
    return $cursor->toArray();
}
// W pliku business.php

// ZAKTUALIZOWANA FUNKCJA (musi zwracać ID zdjęcia)
function get_gallery_images($page = 1, $per_page = 3) {
    $db = get_db();
    $images = [];
    $total_pages = 1;

    if ($db) {
        // Logika filtrująca 
        $filter = [
            '$or' => [
                ['privacy' => 'public'], // Pokaż wszystkie publiczne
                // LUB prywatne, ale tylko jeśli należą do aktualnie zalogowanego
                [
                    'privacy' => 'private',
                    'user_id' => isset($_SESSION['user_id']) ? $_SESSION['user_id'] : 'brak'
                ]
            ]
        ];

        $total_count = $db->photos->countDocuments($filter);
        $total_pages = ceil($total_count / $per_page);
        $offset = ($page - 1) * $per_page;

        $cursor = $db->photos->find($filter, [
            'limit' => $per_page,
            'skip' => $offset,
            'sort' => ['upload_date' => -1]
        ]);
        
        foreach ($cursor as $doc) {
            $images[] = [
                'id' => (string)$doc['_id'],
                'filename' => $doc['filename'],
                'title' => $doc['title'],
                'author' => $doc['author'],
                'privacy' => $doc['privacy'] ?? 'public' // Informacja dla widoku
            ];
        }
    } else {
        // Fallback dla plików (pomijamy, bo MongoDB jest wymagane w tym etapie)
    }
    
    return ['images' => $images, 'pages' => $total_pages, 'current' => $page];
}

// --- NOWE FUNKCJE DO KOSZYKA (SESJI) ---

function save_selected_photos($selected_ids) {
    if (!isset($_SESSION['saved_photos'])) {
        $_SESSION['saved_photos'] = [];
    }

    $db = get_db();
    if (!$db) return; // Uproszczenie dla wersji bez DB

    foreach ($selected_ids as $id) {
        // Sprawdzamy, czy już jest w sesji, żeby nie dublować
        if (!isset($_SESSION['saved_photos'][$id])) {
            // Pobieramy szczegóły zdjęcia z bazy, żeby mieć tytuł i nazwę pliku w koszyku
            try {
                $photo = $db->photos->findOne(['_id' => new MongoDB\BSON\ObjectId($id)]);
                if ($photo) {
                    $_SESSION['saved_photos'][$id] = [
                        'id' => $id,
                        'filename' => $photo['filename'],
                        'title' => $photo['title'],
                        'quantity' => 1 // Domyślna ilość [cite: 124]
                    ];
                }
            } catch (Exception $e) { continue; }
        }
    }
}

function remove_selected_photos($ids_to_remove) {
    if (isset($_SESSION['saved_photos'])) {
        foreach ($ids_to_remove as $id) {
            unset($_SESSION['saved_photos'][$id]);
        }
    }
}

function get_saved_photos() {
    return $_SESSION['saved_photos'] ?? [];
}

// --- NOWE FUNKCJE DO REJESTRACJI I LOGOWANIA ---

function register_user($post, $files) {
    $db = get_db();
    if (!$db) return ['status' => 'error', 'msg' => 'Brak połączenia z bazą.'];

    $login = $post['login'];
    $email = $post['email'];
    $pass = $post['pass'];
    $pass2 = $post['pass2'];

    // Walidacja haseł
    if ($pass !== $pass2) return ['status' => 'error', 'msg' => 'Hasła nie są identyczne.'];

    // Sprawdzenie unikalności loginu [cite: 108]
    if ($db->users->countDocuments(['login' => $login]) > 0) {
        return ['status' => 'error', 'msg' => 'Login jest już zajęty.'];
    }

    // Obsługa zdjęcia profilowego
    $profile_pic = 'default.png'; // Jeśli nie wybrano
    if (isset($files['avatar']) && $files['avatar']['error'] == 0) {
         $allowed = ['image/jpeg', 'image/png'];
         $finfo = finfo_open(FILEINFO_MIME_TYPE);
         $mime = finfo_file($finfo, $files['avatar']['tmp_name']);
         
         if (in_array($mime, $allowed)) {
             $ext = pathinfo($files['avatar']['name'], PATHINFO_EXTENSION);
             $new_name = uniqid('profile_') . '.' . $ext;
             // Zapis miniatury do ProfilesFoto 
             // Rozmiar np. 100x100
             create_thumbnail($files['avatar']['tmp_name'], 'public/ProfilesFoto/' . $new_name, $mime, 100, 100);
             $profile_pic = $new_name;
         }
    }

    // Zapis użytkownika (hashowanie hasła) [cite: 109]
    $db->users->insertOne([
        'email' => $email,
        'login' => $login,
        'password' => password_hash($pass, PASSWORD_DEFAULT),
        'avatar' => $profile_pic,
        'created_at' => new MongoDB\BSON\UTCDateTime()
    ]);

    return ['status' => 'ok', 'msg' => 'Rejestracja pomyślna. Możesz się zalogować.'];
}

function login_user($login, $password) {
    $db = get_db();
    if (!$db) return ['status' => 'error', 'msg' => 'Błąd bazy danych.'];

    $user = $db->users->findOne(['login' => $login]);

    // Weryfikacja hasła 
    if ($user && password_verify($password, $user['password'])) {
        // Zapis do sesji [cite: 114]
        $_SESSION['user_id'] = (string)$user['_id'];
        $_SESSION['user_login'] = $user['login'];
        // Zapisz też avatar do wyświetlania w nagłówku
        $_SESSION['user_avatar'] = $user['avatar'] ?? 'default.png'; 
        return ['status' => 'ok', 'msg' => 'Zalogowano pomyślnie.'];
    }

    return ['status' => 'error', 'msg' => 'Błędny login lub hasło.']; // [cite: 115]
}
?>