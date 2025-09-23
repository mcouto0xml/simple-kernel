use std::io;

const TERMO: &str = "amigo";


// ====================================================================== //
//                         TERMO EM RUST                                  //
// ====================================================================== //


// Loop principal do jogo
fn main () {
    let palavra = digite();
    println!("A palavra final era: {}", palavra)

}

// Função responsável por manter um loop de escrever até o input ser idêntico a palavra da vez
fn digite() -> String {


    let mut input: String = String::new();
    println!("Digite uma palavra de 5 letras...");

    io::stdin().read_line(&mut input).expect("Erro");


    let is_num: i32 = input.trim().parse().unwrap_or(0);

    if is_num == 0 {
        let mut palavra: String = input.trim().to_string();
        palavra = palavra.to_lowercase();
        if palavra.chars().count() != 5 {
            println!("O tamanho da sua palavra é diferente de 5 letras, digite novamente!");
            println!("");
            println!("=============================================================");
            println!("");
            return digite();
        };
        let resultado = comparar(palavra.clone(), TERMO.to_string());
        if resultado == true{
            return palavra
        }
        else{
            println!("");
            println!("=============================================================");
            println!("");
            return digite()
        }
    }
    else{
        println!("Sua palavra não é uma string, digite novamente!");
        println!("");
        println!("=============================================================");
        println!("");
        digite()
    }


}

// Função responsável por comparar a palavra inputada com a do termo
fn comparar(word: String, wordle: String) -> bool {
    let word_list: Vec<char> = word.chars().collect();
    let wordle_list: Vec<char> = wordle.chars().collect();

    if word_list == wordle_list {
        println!("Parabéns você acertou!!! Beijos do Morilo S2");
        return true
    }

    for (index, item) in word_list.iter().enumerate(){
        if wordle_list.contains(&item) {
            if *item == wordle_list[index] {
                println!("A letra: {} está na palavra e está no lugar certo!", &item);
            } 
            else{
                println!("A letra: {} está na palavra, mas não se encontra no lugar certo!", &item);
            }

        }
        else{
            println!("A letra: {} não está na palavra",&item);
        }
    }

    return false
}


