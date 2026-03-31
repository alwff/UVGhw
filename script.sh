USERNAME="alwff"

clone_and_move () {
  REPO_NAME=$1
  TARGET_DIR=$2

  echo "-----------------------------"
  echo "Processing $REPO_NAME..."

  if git clone "https://github.com/$USERNAME/$REPO_NAME"; then
    mv "$REPO_NAME" "$TARGET_DIR/"
    rm -rf "$TARGET_DIR/$REPO_NAME/.git"
    rm -rf "$REPO_NAME"
    echo "✅ $REPO_NAME added"
  else
    echo "❌ Failed: $REPO_NAME"
  fi
}

# -------- Digital2-2025 --------
repos_digital2=(
"AudioWAVthruDACNucleoSM322"
"ESP-NOW"
"lab7Digital2"
"lab6Digital2"
"lab5Digital2"
"Slave-2"
"Slave-1-Fabrica-de-Papas-Fritas"
"Master-Fabrica-de-Papas-Fritas"
"I2Cslave2"
"I2Cslave1"
"lab3SPI"
"lab2Digital2"
"Lab1-JuegoPulsadores-Digital2"
)

for repo in "${repos_digital2[@]}"; do
  clone_and_move "$repo" "Digital2-2025"
done

# -------- Microcontroladores-2024 --------
repos_micro=(
"PROYECTO2"
"postlaboratorio6"
"lab6-completo"
"lab5-SERVOS"
"lab4comparador"
"Prelab4-Contador8bits"
"Proyecto1Reloj"
"Laboratorio3"
"Laboratorio2-completo"
"Lab2"
"Lab1-Sumador4b"
)

for repo in "${repos_micro[@]}"; do
  clone_and_move "$repo" "Microcontroladores-2024"
done

echo "-----------------------------"
echo "Uploading everything..."

git add .
git commit -m "Added all projects organized by course"
