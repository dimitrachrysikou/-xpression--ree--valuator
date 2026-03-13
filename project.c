#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAXLEN 201

// Δομή για το δυαδικό δέντρο
typedef struct Node {
    char dedomena;                // Δεδομένα του κόμβου (αριθμός ή τελεστής)
    struct Node *aristera;        // Δείκτης στον αριστερό υποκόμβο
    struct Node *dejia;           // Δείκτης στον δεξιό υποκόμβο
} Node;


// Συνάρτηση για δημιουργία νέου κόμβου
Node* dhmiourgiakombou(char dedomena) {
    Node* newNode = (Node*)malloc(sizeof(Node));

    newNode->dedomena = dedomena;
    newNode->aristera = NULL;
    newNode->dejia = NULL;
    return newNode;
}


// Συνάρτηση για υπολογισμό προτεραιότητας των τελεστών
int proteraiotita(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/' || op == '%') return 2;
    return 0;  // Γενική περίπτωση
}


//Ελεγχος για την σψστη εισαγωγη τελεστων
int elegxosEgkurwnXaraktirwn(char* expression) {
    for (int i = 0; expression[i] != '\0'; i++) {
        char ch = expression[i];
        if (!isdigit(ch) && ch != '+' && ch != '-' && ch != '*' && ch != '/' && ch != '%' &&
            ch != '(' && ch != ')' && !isspace(ch)) {
            return 0; // Βρέθηκε μη έγκυρος χαρακτήρας
        }
    }
    return 1; // Όλοι οι χαρακτήρες είναι έγκυροι
}


//Ελεγχος για τον σωστο αριθμο παρενθεσεων
int elegxosParenThesewn(char* expression) {
    int balance = 0;
    for (int i = 0; expression[i] != '\0'; i++) {
        if (expression[i] == '('){
            balance++;
        } 
        if (expression[i] == ')'){
            balance--;
        } 
        if (balance < 0){ // Κλείνει παρένθεση χωρίς ανοικτή
            return 0;
        }  
    }
    return balance == 0; // Πρέπει να ισορροπεί
}

//Βασικοι ελεγχοι
int elegxosOrthsDomhs(char* expression) {
    int prevWasOperand = 0, prevWasOperator = 0, prevWasParen = 0;

    for (int i = 0; expression[i] != '\0'; i++) {
        char ch = expression[i];
        if (isdigit(ch)) {
            if (prevWasOperand){  // Δύο αριθμοί χωρίς τελεστή ανάμεσά τους
                return 0;
            } 
            prevWasOperand = 1;
            prevWasOperator = 0;
            prevWasParen = 0;
        } else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%') {
            if (prevWasOperator || !prevWasOperand){ // Τελεστής χωρίς ορίσματα
                return 0;
            }  
            prevWasOperand = 0;
            prevWasOperator = 1;
            prevWasParen = 0;
        } else if (ch == '(') {
            prevWasOperand = 0;
            prevWasOperator = 0;
            prevWasParen = 1;
        } else if (ch == ')') {
            if (!prevWasOperand && !prevWasParen){  // Κλείνει παρένθεση χωρίς προηγούμενο αριθμό ή παρένθεση
                return 0;
            }  
            prevWasOperand = 0;
            prevWasOperator = 0;
            prevWasParen = 1;
        }
    }
    return 1; // Δομή σωστή
}

// Συνάρτηση για την ανάλυση της παράστασης και δημιουργία του δυαδικού δέντρου
Node* analyse_parastasi(char* expression) {
    Node* root = NULL;
    Node* current = NULL;
    Node* stack[MAXLEN]; // Στοίβα για τους τελεστές
    int stackTop = -1;
    Node* operandStack[MAXLEN]; // Στοίβα για τα operands (αριθμούς και υποδέντρα)
    int operandStackTop = -1;

    for (int i = 0; expression[i] != '\0'; i++) {
        char ch = expression[i];

        if (isdigit(ch)) {
            // Αν συναντήσουμε αριθμό, τον προσθέτουμε στο δέντρο
            Node* numNode = dhmiourgiakombou(ch);
            operandStack[++operandStackTop] = numNode;
        }
        else if (ch == '(') {
            // Ανοίγουμε μια νέα παρένθεση
            stack[++stackTop] = dhmiourgiakombou(ch);  // Προσθέτουμε στην στοίβα
        }
        else if (ch == ')') {
            // Κλείνουμε παρένθεση
            while (stackTop >= 0 && stack[stackTop]->dedomena != '(') {
                // Αντιμετωπίζουμε την έκφραση με τελεστές
                Node* operatorNode = stack[stackTop--];
                Node* right = operandStack[operandStackTop--];
                Node* left = operandStack[operandStackTop--];
                operatorNode->aristera = left;
                operatorNode->dejia = right;
                operandStack[++operandStackTop] = operatorNode;
            }
            stackTop--;  // Αφαιρούμε το '('
        }
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%') {
            // Βρίσκουμε τελεστή
            while (stackTop >= 0 && proteraiotita(stack[stackTop]->dedomena) >= proteraiotita(ch)) {
                Node* operatorNode = stack[stackTop--];
                Node* right = operandStack[operandStackTop--];
                Node* left = operandStack[operandStackTop--];
                operatorNode->aristera = left;
                operatorNode->dejia = right;
                operandStack[++operandStackTop] = operatorNode;
            }
            stack[++stackTop] = dhmiourgiakombou(ch); // Προσθέτουμε τον τελεστή στη στοίβα
        }
    }

    // Εκτέλεση υπολοίπων τελεστών
    while (stackTop >= 0) {
        Node* operatorNode = stack[stackTop--];
        Node* right = operandStack[operandStackTop--];
        Node* left = operandStack[operandStackTop--];
        operatorNode->aristera = left;
        operatorNode->dejia = right;
        operandStack[++operandStackTop] = operatorNode;
    }

    root = operandStack[operandStackTop];  // Η τελική ρίζα του δέντρου είναι στο τέλος της στοίβας
    return root;
}

// Συνάρτηση για υπολογισμό του αποτελέσματος από το δυαδικό δέντρο
int ypologismos(Node* diadromh) {
    if (diadromh == NULL) {
        return 0;
    }
    // Αν είναι αριθμός, επιστρέφουμε την αριθμητική του τιμή
    if (isdigit(diadromh->dedomena)) {
        return diadromh->dedomena - '0';
    }

    // Αν είναι τελεστής, καλούμε την αντίστοιχη πράξη
    int aristeraVal = ypologismos(diadromh->aristera);
    int dejiaVal = ypologismos(diadromh->dejia);

    switch (diadromh->dedomena) {
        case '+': return aristeraVal + dejiaVal;
        case '-': return aristeraVal - dejiaVal;
        case '*': return aristeraVal * dejiaVal;
        case '/': return aristeraVal / dejiaVal;
        case '%': return aristeraVal % dejiaVal;
        default: return 0;
    }
}

// Συνάρτηση για την εμφάνιση της προθεσmatikhs μορφής
void prothematikh(Node* diadromh) {
    if (diadromh != NULL) {
        printf("%c ", diadromh->dedomena);
        prothematikh(diadromh->aristera);
        prothematikh(diadromh->dejia);
    }
}

// Συνάρτηση για την εμφάνιση της μεταθετικής μορφής
void metathematikh(Node* diadromh) {
    if (diadromh != NULL) {
        metathematikh(diadromh->aristera);
        metathematikh(diadromh->dejia);
        printf("%c ", diadromh->dedomena);
    }
}

// Συνάρτηση για την εκτύπωση του δυαδικού δέντρου
int ipsos(Node* root) {
    if (root == NULL){
        return 0;
    } 
    int leftHeight = ipsos(root->aristera);
    int rightHeight = ipsos(root->dejia);
    return fmax(leftHeight, rightHeight) + 1;
}

// Εκτύπωση ενός επιπέδου κόμβων
void ektypwse_epipedo(Node* root, int epipedo, int spaces, int isLeft) {
    if (root == NULL) {
        for (int i = 0; i < spaces; i++){
            printf(" ");
        } 
        return;
    }

    if (epipedo == 1) {
        printf("%*s[ %c ]%*s", isLeft ? spaces / 2 : 0, "", root->dedomena, spaces / 2, "");
    } else if (epipedo > 1) {
        ektypwse_epipedo(root->aristera, epipedo - 1, spaces / 2, 1);
        ektypwse_epipedo(root->dejia, epipedo - 1, spaces / 2, 0);
    }
}

// Εκτύπωση γραμμών σύνδεσης
void ektypwse_syndeseis(Node* root, int epipedo, int spaces) {
    if (root == NULL || (root->aristera == NULL && root->dejia == NULL)) {
        for (int i = 0; i < spaces; i++){
            printf(" ");
        }
        return;
    }

    if (epipedo == 1) {
        printf("%*s", spaces / 2 - 2, "");
        if (root->aristera != NULL){
            printf(" /");
        } 
        if (root->dejia != NULL){
            printf("\\");
        }
        printf("%*s", spaces / 2 - 2, "");
    } else if (epipedo > 1) {
        ektypwse_syndeseis(root->aristera, epipedo - 1, spaces / 2);
        ektypwse_syndeseis(root->dejia, epipedo - 1, spaces / 2);
    }
}

// Συνάρτηση για εκτύπωση του δέντρου
void ektypwshdentrou(Node* root,int keno) {
    int h = ipsos(root); // Υπολογισμός ύψους
    int spaces = pow(2, h) * 2; // Αρχικό μέγιστο κενό

    for (int i = 1; i <= h; i++) {
        // Εκτύπωση κόμβων επιπέδου
        ektypwse_epipedo(root, i, spaces, 1);
        printf("\n");

        // Εκτύπωση συνδέσεων
        if (i < h) {
            ektypwse_syndeseis(root, i, spaces);
            printf("\n");
        }

        // Μείωση του κενού για τα επόμενα επίπεδα
        spaces /= 2;
    }
}

// Συνάρτηση για την είσοδο της παράστασης και δημιουργία του δυαδικού δέντρου
void eisodosxrhsth(char* array, Node** diadromh) {
    printf("Dwse mia mathimatikh parastash (p.x. 3 + 4 * 5): ");
    fgets(array, MAXLEN, stdin);
    array[strcspn(array, "\n")] = 0;

    if (!elegxosEgkurwnXaraktirwn(array)) {
        printf("Lathos: I parastash periexei mh egkuroys xarakthres!\n");
        return;
    }
    if (!elegxosParenThesewn(array)) {
        printf("Lathos: Mh isorrophmenes parenTheseis!\n");
        return;
    }
    if (!elegxosOrthsDomhs(array)) {
        printf("Lathos: Mh egkyrh domh parastashs!\n");
        return;
    }

    *diadromh = analyse_parastasi(array);
    printf("Parastash dexth!\n");
}



// Κύρια συνάρτηση
int main() {
    char array[MAXLEN];
    int epilogh;
    Node* diadromh = NULL;

    do {
        printf("\nMenu:\n");
        printf("1. Eisodos parastashs\n");
        printf("2. Ypologismos parastashs\n");
        printf("3. Emfanish prothesmatikhs morfhs\n");
        printf("4. Emfanish metathesmatikhs morfhs\n");
        printf("5. Ektyposh dyadikou dendrou\n");
        printf("0. Exodos\n");
        printf("Epilexte apo ta parapanw: ");
        scanf("%d", &epilogh);
        getchar();  // Κατανάλωση του '\n' χαρακτήρα

        if (epilogh == 1) {
            eisodosxrhsth(array, &diadromh);
        } 
        else if (epilogh > 0 && epilogh <= 5) {
            if (diadromh == NULL) {
                printf("Den exete eisagei parastash akoma!\n");
            } 
            else {
                switch (epilogh) {
                    case 2: {
                        int result = ypologismos(diadromh); 
                        printf("To apotelesma ths parastashs einai: %d\n", result); 
                        break;
                    }
                    case 3: prothematikh(diadromh);{
                        break;
                    }
                    case 4: metathematikh(diadromh);{
                        break;
                    }
                    case 5: ektypwshdentrou(diadromh, 0);{
                        break;
                    } 
                }
            }
        }
        else if (epilogh != 0) {
            printf("Mh egkyrh epilogh. Parakalw epilexte jana.\n");
        }
    } while (epilogh != 0);

    printf("Exodos apo to programma...\n");

    return 0;
}