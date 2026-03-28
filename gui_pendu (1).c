// Jeu du Pendu avec interface graphique GTK (C, GTK3) — Version colorée
// macOS (Homebrew):
//   brew install gtk+3 pkg-config
//   cc -Wall -O2 -o pendu gui_pendu.c $(pkg-config --cflags --libs gtk+-3.0)
// Linux (Debian/Ubuntu):
//   sudo apt-get install libgtk-3-dev pkg-config
//   cc -Wall -O2 -o pendu gui_pendu.c $(pkg-config --cflags --libs gtk+-3.0)
// Exécution: ./pendu

#include <gtk/gtk.h>
#include <gio/gio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ------------------------- Constantes & Mots -------------------------
#define TENTATIVES_MAX 8
#define LONGUEUR_MAX   64

static const char *MOT_FACILE        = "carte";
static const char *MOT_INTERMEDIAIRE = "VoiTure";
static const char *MOT_DIFFICILE     = "programmation";

// ------------------------- Etat du Jeu -------------------------
typedef struct {
    char   mot[LONGUEUR_MAX];
    bool   lettres_essai[26];   // A-Z
    int    erreurs;
    int    niveau;              // 1..3
    GtkWidget *lbl_mot;
    GtkWidget *lbl_tentatives;
    GtkWidget *lbl_essais;
    GtkWidget *zone_dessin;     // DrawingArea pour dessiner le pendu
    GtkWidget *grille_clavier;  // Grille des boutons A-Z
    GtkWidget *btn_rejouer;
} GameState;

// ------------------------- Prototypes -------------------------
static void demarrer_jeu(GameState *g);
static void choisir_niveau(GameState *g, GtkWindow *parent);
static void reinitialiser_etat(GameState *g, const char *mot, int niveau);
static void actualiser_affichage(GameState *g);
static gboolean on_draw(GtkWidget *widget, cairo_t *cr, gpointer data);
static void on_lettre_clicked(GtkButton *button, gpointer user_data);
static void on_rejouer(GtkButton *button, gpointer user_data);
static bool toutes_lettres_trouvees(GameState *g);
static void desactiver_clavier(GameState *g, gboolean etat);
static void message_info(GtkWindow *parent, const char *titre, const char *texte);
static void construire_ui(GtkApplication *app, gpointer user_data);
static GtkWidget* construire_clavier(GameState *g);
static void charger_css_global(void);

// ------------------------- Utilitaires -------------------------
static inline int idx_lettre(char c) {
    if (!isalpha((unsigned char)c)) return -1;
    return toupper((unsigned char)c) - 'A';
}

static inline bool lettre_presente(GameState *g, char c) {
    for (size_t i = 0; g->mot[i]; ++i) {
        if (toupper((unsigned char)g->mot[i]) == toupper((unsigned char)c)) return true;
    }
    return false;
}

static void reinitialiser_etat(GameState *g, const char *mot, int niveau) {
    memset(g->lettres_essai, 0, sizeof(g->lettres_essai));
    g->erreurs = 0;
    g->niveau = niveau;
    g_strlcpy(g->mot, mot, LONGUEUR_MAX);
}

static bool toutes_lettres_trouvees(GameState *g) {
    for (size_t i = 0; g->mot[i]; ++i) {
        if (isalpha((unsigned char)g->mot[i])) {
            int idx = idx_lettre(g->mot[i]);
            if (idx < 0 || !g->lettres_essai[idx]) return false;
        }
    }
    return true;
}

// ------------------------- Thème CSS -------------------------
static void charger_css_global(void) {
    static const char *css =
        "window { background-image: linear-gradient(to bottom, #a7e9af, #e0f7e0); }\n"
        "headerbar { background-image: linear-gradient(to right, #4CAF50, #8BC34A); color: white; }\n"
        "headerbar label { color: white; }\n"
        "#lblMot { color: #333333; font-weight: 900; font-size: 2.5em; margin-bottom: 10px; }\n"
        "#lblInfo { color: #555555; font-size: 1.1em; margin-top: 5px; }\n"
        "#btnLettre { padding: 15px 20px; border-radius: 25px; background: linear-gradient(to bottom right, #66bb6a, #a5d6a7); color: white; font-weight: bold; font-size: 1.3em; transition: all 0.2s ease-in-out; border: 2px solid #4caf50; }\n"
        "#btnLettre:hover { background: linear-gradient(to bottom right, #81c784, #c8e6c9); border-color: #66bb6a; }\n"
        "#btnLettre:active { background: linear-gradient(to bottom right, #4caf50, #66bb6a); border-color: #388e3c; }\n"
        "#btnLettre:disabled { opacity: 0.3; background: #e0e0e0; color: #aaaaaa; border: 1px solid #cccccc; }\n"
        "#btnRejouer { background: linear-gradient(to bottom, #FFC107, #FFA000); color: white; padding: 15px 30px; border-radius: 30px; font-weight: bold; font-size: 1.4em; transition: all 0.2s ease-in-out; border: 2px solid #FF8F00; }\n"
        "#btnRejouer:hover { background: linear-gradient(to bottom, #FFD700, #FFC107); border-color: #FFB300; }\n"
        "#btnRejouer:active { background: linear-gradient(to bottom, #FFA000, #FF8F00); border-color: #FF6F00; }\n"
        "#cadreClavier { background: rgba(240, 255, 240, 0.9); border-radius: 20px; padding: 20px; box-shadow: 0 6px 12px rgba(0,0,0,0.15); border: 1px solid #d0f0d0; }\n"
        "#zoneDessin { background: #f0f8ff; border-radius: 15px; box-shadow: 0 4px 8px rgba(0,0,0,0.1); }\n";

    GtkCssProvider *prov = gtk_css_provider_new();
    gtk_css_provider_load_from_data(prov, css, -1, NULL);
    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(prov),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );
    g_object_unref(prov);
}

// ------------------------- Dessin du pendu -------------------------
static void dessiner_pendu(cairo_t *cr, int erreurs, int w, int h) {
    double scale = (w < h ? w : h) / 200.0;  // base 200x200
    cairo_scale(cr, scale, scale);

    // Potence (marron foncé, plus chaleureux)
    cairo_set_line_width(cr, 5);
    cairo_set_source_rgb(cr, 0.4, 0.2, 0.05); // Marron foncé
    cairo_move_to(cr, 20, 180); cairo_line_to(cr, 180, 180); // base
    cairo_move_to(cr, 44, 180); cairo_line_to(cr, 44, 20);   // poteau
    cairo_line_to(cr, 120, 20);                              // poutre
    cairo_line_to(cr, 120, 40);                              // corde
    cairo_stroke(cr);

    // Couleur du personnage (dégradé de vert à rouge selon les erreurs)
    double ratio = (double)erreurs / (double)TENTATIVES_MAX;
    double r_char = ratio; // De 0 (vert) à 1 (rouge)
    double g_char = 1.0 - ratio; // De 1 (vert) à 0 (rouge)
    double b_char = 0.2; // Une touche de bleu pour un vert/rouge plus profond
    cairo_set_source_rgb(cr, r_char, g_char, b_char);
    cairo_set_line_width(cr, 4.0); // Lignes plus épaisses pour le personnage

    if (erreurs > 0) { cairo_arc(cr, 120, 58, 16, 0, 2*M_PI); cairo_stroke(cr); }                   // tête
    if (erreurs > 1) { cairo_move_to(cr,120,74); cairo_line_to(cr,120,112); cairo_stroke(cr); }     // tronc
    if (erreurs > 2) { cairo_move_to(cr,120,84); cairo_line_to(cr,95,98);  cairo_stroke(cr); }      // bras G
    if (erreurs > 3) { cairo_move_to(cr,120,84); cairo_line_to(cr,145,98); cairo_stroke(cr); }      // bras D
    if (erreurs > 4) { cairo_move_to(cr,120,112); cairo_line_to(cr,100,142); cairo_stroke(cr); }    // jambe G
    if (erreurs > 5) { cairo_move_to(cr,120,112); cairo_line_to(cr,140,142); cairo_stroke(cr); }    // jambe D
    if (erreurs > 6) { // yeux
        cairo_move_to(cr,113,52); cairo_line_to(cr,117,56);
        cairo_move_to(cr,117,52); cairo_line_to(cr,113,56);
        cairo_move_to(cr,123,52); cairo_line_to(cr,127,56);
        cairo_move_to(cr,127,52); cairo_line_to(cr,123,56);
        cairo_stroke(cr);
    }
    if (erreurs > 7) { cairo_set_source_rgb(cr,0.75,0.10,0.12); cairo_arc(cr,120,66,6, M_PI, 2*M_PI); cairo_stroke(cr); } // bouche
}

static gboolean on_draw(GtkWidget *widget, cairo_t *cr, gpointer data) {
    GameState *g = (GameState *)data;
    GtkAllocation alloc; gtk_widget_get_allocation(widget, &alloc);

    // Fond dégradé pour la zone de dessin
    cairo_pattern_t *pat = cairo_pattern_create_linear(0, 0, alloc.width, alloc.height);
    cairo_pattern_add_color_stop_rgb(pat, 0, 0.9, 0.95, 1.0); // Bleu très clair
    cairo_pattern_add_color_stop_rgb(pat, 1, 0.7, 0.85, 1.0); // Bleu clair
    cairo_set_source(cr, pat);
    cairo_paint(cr);
    cairo_pattern_destroy(pat);

    // Cadre avec ombre subtile
    cairo_set_line_width(cr, 2);
    cairo_set_source_rgb(cr, 0.6, 0.75, 0.9);
    cairo_rectangle(cr, 6, 6, alloc.width-12, alloc.height-12);
    cairo_stroke(cr);

    // Dessin coloré
    dessiner_pendu(cr, g->erreurs, alloc.width, alloc.height);
    return FALSE;
}

// ------------------------- UI & callbacks -------------------------
static void actualiser_affichage(GameState *g) {
    // Construire la chaîne du mot avec lettres/trous
    GString *mot_aff = g_string_new(NULL);
    for (size_t i = 0; g->mot[i]; ++i) {
        char c = g->mot[i];
        if (isalpha((unsigned char)c)) {
            int idx = idx_lettre(c);
            g_string_append_c(mot_aff, (idx >= 0 && g->lettres_essai[idx]) ? c : '_');
        } else {
            g_string_append_c(mot_aff, c);
        }
        g_string_append_c(mot_aff, ' ');
    }
    gtk_label_set_text(GTK_LABEL(g->lbl_mot), mot_aff->str);
    g_string_free(mot_aff, TRUE);

    // Tentatives restantes
    int restantes = TENTATIVES_MAX - g->erreurs;
    char buf[64];
    g_snprintf(buf, sizeof(buf), "Tentatives restantes : %d", restantes);
    gtk_label_set_text(GTK_LABEL(g->lbl_tentatives), buf);

    // Lettres essayées
    GString *s = g_string_new("Lettres essayées : ");
    for (int i = 0; i < 26; ++i) if (g->lettres_essai[i]) { g_string_append_c(s, 'A'+i); g_string_append_c(s, ' '); }
    gtk_label_set_text(GTK_LABEL(g->lbl_essais), s->str);
    g_string_free(s, TRUE);

    // Redessiner le pendu
    gtk_widget_queue_draw(g->zone_dessin);
}

static void terminer_partie(GameState *g, bool victoire) {
    GtkWindow *parent = GTK_WINDOW(gtk_widget_get_toplevel(g->zone_dessin));
    desactiver_clavier(g, TRUE);

    if (victoire) {
        char msg[128]; g_snprintf(msg, sizeof(msg), "Bravo ! Vous avez trouvé le mot : %s", g->mot);
        message_info(parent, "🎉 Victoire ! 🎉", msg);
        // Potentiellement, changer le fond de la fenêtre principale pour une couleur de victoire
        // gtk_widget_override_background_color(GTK_WIDGET(parent), GTK_STATE_FLAG_NORMAL, &((GdkRGBA){0.8, 1.0, 0.8, 1.0}));
    } else {
        char msg[128]; g_snprintf(msg, sizeof(msg), "Dommage… Le mot était : %s", g->mot);
        message_info(parent, "😭 Perdu ! 😭", msg);
        // Potentiellement, changer le fond de la fenêtre principale pour une couleur de défaite
        // gtk_widget_override_background_color(GTK_WIDGET(parent), GTK_STATE_FLAG_NORMAL, &((GdkRGBA){1.0, 0.8, 0.8, 1.0}));
    }

    gtk_widget_set_sensitive(g->btn_rejouer, TRUE);
}

static void on_lettre_clicked(GtkButton *button, gpointer user_data) {
    GameState *g = (GameState *)user_data;
    const char *lbl = gtk_button_get_label(button);
    if (!lbl || !*lbl) return;
    char c = lbl[0];
    int idx = idx_lettre(c);
    if (idx < 0) return;

    gtk_widget_set_sensitive(GTK_WIDGET(button), FALSE); // éviter doublons

    if (!g->lettres_essai[idx]) {
        g->lettres_essai[idx] = true;
        if (!lettre_presente(g, c)) g->erreurs++;
    }

    actualiser_affichage(g);

    if (toutes_lettres_trouvees(g)) { terminer_partie(g, true); return; }
    if (g->erreurs >= TENTATIVES_MAX) { terminer_partie(g, false); return; }
}

static void desactiver_clavier(GameState *g, gboolean etat) {
    GList *children = gtk_container_get_children(GTK_CONTAINER(g->grille_clavier));
    for (GList *l = children; l != NULL; l = l->next)
        gtk_widget_set_sensitive(GTK_WIDGET(l->data), !etat);
    g_list_free(children);
}

static void on_rejouer(GtkButton *button, gpointer user_data) {
    GameState *g = (GameState *)user_data;
    choisir_niveau(g, GTK_WINDOW(gtk_widget_get_toplevel(GTK_WIDGET(button))));
    actualiser_affichage(g);
}

static void message_info(GtkWindow *parent, const char *titre, const char *texte) {
    GtkWidget *d = gtk_message_dialog_new(parent,
        GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        GTK_MESSAGE_INFO, GTK_BUTTONS_OK, "%s", titre);
    gtk_message_dialog_format_secondary_text(GTK_MESSAGE_DIALOG(d), "%s", texte);
    gtk_dialog_run(GTK_DIALOG(d));
    gtk_widget_destroy(d);
}

// ------------------------- (NOUVELLE) choisir_niveau -------------------------
static void choisir_niveau(GameState *g, GtkWindow *parent) {
    GtkWidget *dialog = gtk_dialog_new_with_buttons(
        "Choisissez le niveau", parent,
        GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        "Débutant", 1, "Intermédiaire", 2, "Expert", 3, NULL);

    GtkWidget *content = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    GtkWidget *lbl = gtk_label_new(
        "1. Débutant (mot court)\n"
        "2. Intermédiaire (majuscules/minuscules)\n"
        "3. Expert (mot long)");
    gtk_container_add(GTK_CONTAINER(content), lbl);
    gtk_widget_show_all(dialog);

    int resp = gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);

    const char *mot = MOT_FACILE; 
    int n = 1;
    if (resp == 2) { mot = MOT_INTERMEDIAIRE; n = 2; }
    else if (resp == 3) { mot = MOT_DIFFICILE; n = 3; }

    reinitialiser_etat(g, mot, n);

    // Réactiver tous les boutons du clavier
    if (g->grille_clavier) {
        GList *children = gtk_container_get_children(GTK_CONTAINER(g->grille_clavier));
        for (GList *l = children; l; l = l->next) gtk_widget_set_sensitive(GTK_WIDGET(l->data), TRUE);
        g_list_free(children);
    }

    // Désactiver "Rejouer" pendant une partie
    if (g->btn_rejouer) gtk_widget_set_sensitive(g->btn_rejouer, FALSE);
}

// ------------------------- Construction UI -------------------------
static GtkWidget* construire_clavier(GameState *g) {
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 8);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 8);

    const char *alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    for (int i = 0; i < 26; ++i) {
        char label[2] = { alphabet[i], '\0' };
        GtkWidget *btn = gtk_button_new_with_label(label);
        gtk_widget_set_name(btn, "btnLettre"); // appliquera le CSS
        g_signal_connect(btn, "clicked", G_CALLBACK(on_lettre_clicked), g);
        int row = i / 13; int col = i % 13; // 2 lignes de 13
        gtk_grid_attach(GTK_GRID(grid), btn, col, row, 1, 1);
    }
    return grid;
}

static void construire_ui(GtkApplication *app, gpointer user_data) {
    GameState *g = (GameState *)user_data;

    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), "Jeu du Pendu");
    gtk_window_set_default_size(GTK_WINDOW(win), 860, 580);

    // HeaderBar moderne
    GtkWidget *header = gtk_header_bar_new();
    gtk_header_bar_set_title(GTK_HEADER_BAR(header), "Jeu du Pendu");
    gtk_header_bar_set_subtitle(GTK_HEADER_BAR(header), "Devine le mot sans te faire pendre !");
    gtk_header_bar_set_show_close_button(GTK_HEADER_BAR(header), TRUE);
    gtk_window_set_titlebar(GTK_WINDOW(win), header);

    // Charger le thème CSS pour l’appli
    charger_css_global();

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_container_add(GTK_CONTAINER(win), root);

    // Barre supérieure: mot + tentatives
    GtkWidget *box_top = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_box_pack_start(GTK_BOX(root), box_top, FALSE, FALSE, 0);

    g->lbl_mot = gtk_label_new("");
    gtk_widget_set_name(g->lbl_mot, "lblMot");
    PangoAttrList *attrs = pango_attr_list_new();
    pango_attr_list_insert(attrs, pango_attr_scale_new(PANGO_SCALE_XX_LARGE));
    gtk_label_set_attributes(GTK_LABEL(g->lbl_mot), attrs);
    pango_attr_list_unref(attrs);
    gtk_box_pack_start(GTK_BOX(box_top), g->lbl_mot, FALSE, FALSE, 0);

    g->lbl_tentatives = gtk_label_new("Tentatives restantes : 8");
    gtk_widget_set_name(g->lbl_tentatives, "lblInfo");
    gtk_box_pack_start(GTK_BOX(box_top), g->lbl_tentatives, FALSE, FALSE, 0);

    g->lbl_essais = gtk_label_new("Lettres essayées : ");
    gtk_widget_set_name(g->lbl_essais, "lblInfo");
    gtk_box_pack_start(GTK_BOX(box_top), g->lbl_essais, FALSE, FALSE, 0);

    // Zone centrale: dessin + clavier
    GtkWidget *paned = gtk_paned_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(root), paned, TRUE, TRUE, 0);

    // Zone dessin
    g->zone_dessin = gtk_drawing_area_new();
    gtk_widget_set_size_request(g->zone_dessin, 390, 390);
    gtk_widget_set_name(g->zone_dessin, "zoneDessin");
    g_signal_connect(g->zone_dessin, "draw", G_CALLBACK(on_draw), g);
    gtk_paned_pack1(GTK_PANED(paned), g->zone_dessin, TRUE, FALSE);

    // Clavier
    g->grille_clavier = construire_clavier(g);
    GtkWidget *frame_clavier = gtk_frame_new("Clavier");
    gtk_widget_set_name(frame_clavier, "cadreClavier");
    gtk_container_add(GTK_CONTAINER(frame_clavier), g->grille_clavier);

    // Centrer le clavier dans un GtkBox
    GtkWidget *clavier_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_box_set_homogeneous(GTK_BOX(clavier_box), TRUE);
    gtk_box_pack_start(GTK_BOX(clavier_box), frame_clavier, TRUE, TRUE, 0);
    gtk_paned_pack2(GTK_PANED(paned), clavier_box, TRUE, FALSE);

    // Barre inférieure: bouton rejouer
    GtkWidget *box_bottom = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    gtk_box_pack_end(GTK_BOX(root), box_bottom, FALSE, FALSE, 0);

    g->btn_rejouer = gtk_button_new_with_label("Rejouer");
    gtk_widget_set_name(g->btn_rejouer, "btnRejouer");
    gtk_widget_set_sensitive(g->btn_rejouer, FALSE);
    g_signal_connect(g->btn_rejouer, "clicked", G_CALLBACK(on_rejouer), g);
    gtk_box_pack_end(GTK_BOX(box_bottom), g->btn_rejouer, FALSE, FALSE, 0);

    gtk_widget_show_all(win);

    // Démarrer une partie dès l'ouverture
    choisir_niveau(g, GTK_WINDOW(win));
    actualiser_affichage(g);
}

// ------------------------- Lancement -------------------------
static void demarrer_jeu(GameState *g) {
    GtkApplication *app = gtk_application_new("com.example.pendu.color", 0);
    g_signal_connect(app, "activate", G_CALLBACK(construire_ui), g);
    (void)g_application_run(G_APPLICATION(app), 0, NULL);
    g_object_unref(app);
}

// ------------------------- Entrée principale -------------------------
int main(void) {
    GameState g; memset(&g, 0, sizeof(g));
    demarrer_jeu(&g);
    return 0;
}
