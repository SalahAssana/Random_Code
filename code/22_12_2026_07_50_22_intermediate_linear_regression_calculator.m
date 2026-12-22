% Linear Regression Calculator

% Import necessary libraries
import javax.swing.*;
import java.awt.*;
import java.awt.event.*;

class LinearRegressionCalculator {
    public static void main(String[] args) {
        // Create a GUI to accept input values for coefficients and predict output values
        JFrame frame = new JFrame("Linear Regression Calculator");
        JPanel panel = new JPanel();

        JLabel coefficient1Label = new JLabel("Coefficient 1: ");
        JTextField coefficient1Field = new JTextField(10);
        panel.add(coefficient1Label);
        panel.add(coefficient1Field);

        JLabel coefficient2Label = new JLabel("Coefficient 2: ");
        JTextField coefficient2Field = new JTextField(10);
        panel.add(coefficient2Label);
        panel.add(coefficient2Field);

        JButton predictButton = new JButton("Predict");
        panel.add(predictButton);

        JTextArea outputText = new JTextArea(10, 20);
        panel.add(new JScrollPane(outputText));

        frame.getContentPane().add(panel);
        frame.pack();
        frame.setVisible(true);

        // Define a function to perform linear regression
        public double[] predict(double[] coefficients, double[] inputs) {
            int n = inputs.length;
            double[] outputs = new double[n];
            for (int i = 0; i < n; i++) {
                outputs[i] = coefficients[0] + coefficients[1] * inputs[i];
            }
            return outputs;
        }

        // Define a function to calculate the mean squared error
        public double calculateMSE(double[] predicted, double[] actual) {
            int n = predicted.length;
            double sum = 0;
            for (int i = 0; i < n; i++) {
                sum += Math.pow(predicted[i] - actual[i], 2);
            }
            return sum / n;
        }

        // Define a function to perform the prediction and display the results
        public void predictAndDisplay(double[] coefficients, double[] inputs) {
            double[] predicted = predict(coefficients, inputs);
            double mse = calculateMSE(predicted, actualInputs);

            StringBuilder sb = new StringBuilder();
            for (int i = 0; i < inputs.length; i++) {
                sb.append("Predicted: ").append(String.format("%.2f", predicted[i])).append("\n");
                sb.append("Actual: ").append(String.format("%.2f", actualInputs[i])).append("\n");
            }
            outputText.setText(sb.toString());
        }

        // Get the input coefficients and perform prediction
        predictButton.addActionListener(new ActionListener() {
            public void actionPerformed(ActionEvent e) {
                try {
                    double[] coefficients = new double[2];
                    coefficients[0] = Double.parseDouble(coefficient1Field.getText());
                    coefficients[1] = Double.parseDouble(coefficient2Field.getText());
                    predictAndDisplay(coefficients, actualInputs);
                } catch (NumberFormatException ex) {
                    JOptionPane.showMessageDialog(frame, "Invalid input. Please enter valid numbers.");
                }
            }
        });
    }

    // Synthetic data
    static double[] actualInputs = new double[10];
    static {
        for (int i = 0; i < actualInputs.length; i++) {
            actualInputs[i] = i * 2;
        }
    }
}