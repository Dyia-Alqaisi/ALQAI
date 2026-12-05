# Day 2 — glossary and sources

Every term in the Day 2 teaching materials, with a plain-English definition and the source it comes from.
Numbers [1]–[26] match the deck appendix, trainer guide, worksheets and cards.
Aligned to the deck appendix: 2026-12-05. Creatures, timings and trial protocols are workshop teaching choices.

## Shared references — deck appendix [1]–[26]

| Ref | Source |
|---|---|
| [1] | Google for Developers — Machine Learning Glossary. [developers.google.com/machine-learning/glossary](https://developers.google.com/machine-learning/glossary) |
| [2] | Google ML Crash Course — Thresholds and the confusion matrix; Accuracy, recall, precision and related metrics. […/classification/thresholding](https://developers.google.com/machine-learning/crash-course/classification/thresholding) · […/classification/accuracy-precision-recall](https://developers.google.com/machine-learning/crash-course/classification/accuracy-precision-recall) |
| [3] | Google ML Crash Course — Dividing the original dataset (training, validation, test). [developers.google.com/machine-learning/crash-course/overfitting/dividing-datasets](https://developers.google.com/machine-learning/crash-course/overfitting/dividing-datasets) |
| [4] | Google ML Crash Course — Overfitting. [developers.google.com/machine-learning/crash-course/overfitting/overfitting](https://developers.google.com/machine-learning/crash-course/overfitting/overfitting) |
| [5] | Google ML Crash Course — Linear regression: Loss. [developers.google.com/machine-learning/crash-course/linear-regression/loss](https://developers.google.com/machine-learning/crash-course/linear-regression/loss) |
| [6] | Google — Teachable Machine: application and official FAQ / interface text. [teachablemachine.withgoogle.com](https://teachablemachine.withgoogle.com/) · [official text](https://teachablemachine.withgoogle.com/assets/i18n/en.json) |
| [7] | Google Creative Lab — Teachable Machine image-training implementation (pretrained MobileNet features + trained classifier). [github.com/googlecreativelab/teachablemachine-community/…/teachable-mobilenet.ts](https://github.com/googlecreativelab/teachablemachine-community/blob/master/libraries/image/src/teachable-mobilenet.ts) |
| [8] | Edge Impulse — Impulse design. [docs.edgeimpulse.com/studio/projects/impulse-design](https://docs.edgeimpulse.com/studio/projects/impulse-design) |
| [9] | Edge Impulse — Model testing. [docs.edgeimpulse.com/studio/projects/model-testing](https://docs.edgeimpulse.com/studio/projects/model-testing) |
| [10] | Edge Impulse — Motion recognition tutorial. [docs.edgeimpulse.com/tutorials/end-to-end/motion-recognition](https://docs.edgeimpulse.com/tutorials/end-to-end/motion-recognition) |
| [11] | AI4K12 — Big Idea 3: Learning, grade-band progression charts. [ai4k12.org/gradeband-progression-charts](https://ai4k12.org/gradeband-progression-charts/) |
| [12] | J. Hong et al. — Crowdsourcing the Perception of Machine Teaching, CHI 2020. [arxiv.org/abs/2002.01618](https://arxiv.org/abs/2002.01618) |
| [13] | fast.ai — Practical Deep Learning, Lesson 1. [course.fast.ai/Lessons/lesson1.html](https://course.fast.ai/Lessons/lesson1.html) |
| [14] | Harvard (edX) — Fundamentals of TinyML. [pll.harvard.edu/course/fundamentals-tinyml](https://pll.harvard.edu/course/fundamentals-tinyml) |
| [15] | MIT RAISE — Day of AI: How Do Machines Learn? [dayofai.org/units/how-do-machines-learn](https://dayofai.org/units/how-do-machines-learn) |
| [16] | T. Michaeli et al. — Data, Trees, and Forests: Decision Tree Learning in K-12 Education, PMLR 207, 2023. [proceedings.mlr.press/v207/michaeli23a](https://proceedings.mlr.press/v207/michaeli23a) |
| [17] | Edge Impulse (Coursera) — Introduction to Embedded Machine Learning. [www.coursera.org/learn/introduction-to-embedded-machine-learning](https://www.coursera.org/learn/introduction-to-embedded-machine-learning) |
| [18] | IBM — What is a neural network? [www.ibm.com/think/topics/neural-networks](https://www.ibm.com/think/topics/neural-networks) |
| [19] | Google ML Crash Course — Neural networks: Nodes and hidden layers. [developers.google.com/machine-learning/crash-course/neural-networks/nodes-hidden-layers](https://developers.google.com/machine-learning/crash-course/neural-networks/nodes-hidden-layers) |
| [20] | E. Sulmont, E. Patitsas, J. R. Cooperstock — What Is Hard about Teaching Machine Learning to Non-Majors? Insights from Classifying Instructors' Learning Goals, ACM TOCE 19(4), Art. 33, 2019. [doi.org/10.1145/3336124](https://doi.org/10.1145/3336124) |
| [21] | DeepLearning.AI / Stanford Online — Machine Learning Specialization (A. Ng). [www.coursera.org/specializations/machine-learning-introduction](https://www.coursera.org/specializations/machine-learning-introduction) |
| [22] | Stanford — CS231n: Deep Learning for Computer Vision, schedule 2025. [cs231n.stanford.edu/2025/schedule.html](https://cs231n.stanford.edu/2025/schedule.html) |
| [23] | University of Helsinki / MinnaLearn — Elements of AI, Chapter 4: Machine learning. [course.elementsofai.com/4](https://course.elementsofai.com/4/) |
| [24] | R. Geirhos et al. — Shortcut learning in deep neural networks, Nature Machine Intelligence 2, 2020. [www.nature.com/articles/s42256-020-00257-z](https://www.nature.com/articles/s42256-020-00257-z) |
| [25] | Mozilla MDN — MediaDevices.getUserMedia() (camera permission and access errors). [developer.mozilla.org/en-US/docs/Web/API/MediaDevices/getUserMedia](https://developer.mozilla.org/en-US/docs/Web/API/MediaDevices/getUserMedia) |
| [26] | TDK InvenSense — MPU-6050 six-axis motion sensor. [invensense.tdk.com/products/motion-tracking/6-axis/mpu-6050](https://invensense.tdk.com/products/motion-tracking/6-axis/mpu-6050/) |

## Glossary

### Part 1 — From examples to a model

| Term | Meaning (plain English) | Source |
|---|---|---|
| Artificial intelligence (AI) | Computer systems that perform complex tasks. | [1] |
| Machine learning (ML) | Learning useful prediction rules from data. | [1] |
| Example / sample | One item of data. | [1] |
| Dataset | A collection of examples. | [1] |
| Input | Data given to a model. | [1] |
| Label | The known answer for an example. | [1] |
| Class | One possible answer category. | [1] |
| Feature | An input detail used by a model. | [1] |
| Model | Learned numbers and structure used for prediction. | [1] |
| Parameter / weight | A number adjusted during training. | [1] |
| Training / retraining | Adjusting model parameters using examples; retraining repeats this process. | [1] |
| Prediction | The model's proposed answer. | [1] |
| Inference | Using a trained model to predict. | [1] |
| Classification / classifier | Predicting a category / a model doing that task. | [1] |
| Regression | Predicting a numerical value. | [1] |
| Generalisation | Useful predictions on new examples. | [1] |
| Overfitting | Fitting training examples without comparable new-data performance. | [1] |
| Underfitting | Failing to capture useful patterns even in training. | [1] |
| Shortcut / noise (activity language) | An unreliable clue / irrelevant variation. Colour is the card shortcut; shape and spots are irrelevant to our intended antenna rule. | [24][3] |

### Part 2 — Training and evaluation

| Term | Meaning | Source |
|---|---|---|
| Training set | Examples used to adjust the model: practice questions. | [3] |
| Development / validation set | Separate examples used to guide improvements: a mock exam. Our classroom development trials are distinct from any internal tool validation split. | [3][7] |
| Final / held-out / untouched test set | Reserved examples evaluated after choices are finished: the final exam. Do not reuse them to choose repairs. | [3] |
| Data leakage | Evaluation information influencing training or model choices, making evaluation less independent. | [3] |
| Trial / protocol (classroom language) | One deliberate presentation with one recorded decision / the written conditions and timing followed for every trial. | [3][2]; local procedure |
| Accuracy | Correct predictions divided by all evaluated trials. Multiply by 100 for a percentage. | [2] |
| Confusion matrix | A count table comparing true classes and predicted classes. Our rows are true classes, columns predicted classes; diagonal cells are correct. | [2] |
| Threshold / decision boundary | A dividing value / division of inputs into predicted classes. The training visual uses one threshold; the image model is more complex. | [2][7] |
| Class score / preview score | A model output for a class on one input. A high score does not itself measure accuracy across trials. | [6][7][2] |
| Representative data | Examples covering the situations the model is expected to face. For our lab: both objects under relevant angles, distances and backgrounds. | [3] |

### Part 3 — Tools and what is inside

| Term | Meaning | Source |
|---|---|---|
| Teachable Machine | Google's browser tool for collecting examples, training and previewing models. | [6] |
| Image frame / webcam | One captured image / a camera supplying images to the browser. Successive frames may be almost identical. | [6][25] |
| Project / model export | A saved editable training project can preserve examples; a model export supplies the trained model for use elsewhere. Verify the recovery project contains its examples. | [6][7] |
| Pretrained / transfer learning | Reusing learning from an earlier task. Our image model reuses an existing image feature extractor while learning a classifier for our classes. | [7] |
| Feature extractor | The part that converts an image into useful numerical features. | [7] |
| Neural network / layer | A model built from connected computation stages / one such stage. Weights control how inputs influence outputs. | [19] |
| Browser permission | A user's authorization for the site to use a camera. Site and operating-system settings can both affect access. | [25] |

### Part 4 — Motion and tomorrow's device

| Term | Meaning | Source |
|---|---|---|
| Sensor / accelerometer | A device producing measurements / a sensor measuring acceleration along axes. | [10] |
| IMU / MPU6050 (Day 3 context) | An inertial measurement unit senses motion; our MPU6050 combines an accelerometer and gyroscope (a sensor of turning motion). Today we show acceleration readings; wiring/settings belong to Day 3. | [10][26] |
| Axis (x, y, z) | One of three measurement directions. | [8][10] |
| Time series / recording | Measurements ordered over time / a saved sequence of measurements. | [8][10] |
| Sample rate / frequency / Hz | Readings per second; Hz means “per second” here. | [8] |
| Window / window size | A short segment of readings / its duration. For example, two seconds at 50 readings/second gives 100 readings per axis. These are illustrative numbers. | [8] |
| Processing / motion features | Turning raw readings into useful summaries used by the classifier. | [8][10] |
| Edge Impulse / impulse / pipeline | A tool for device ML / its linked input, processing and learning blocks / the sequence of stages. | [8][10] |
| Gesture / idle | A named movement class / the no-intended-gesture class for our task. “Idle” is still sensor input and needs examples. | [10]; classroom labels |
| Deployment / edge device | Preparing the trained pipeline to run on a device / the local device that uses it. Today's image model is not tomorrow's motion model. | [8][10] |

## Teaching limits

- Creatures show shortcut learning; they do not show how a neural network reasons.
- The threshold demo selects one number; Teachable Machine trains a richer classifier.
- 40–60 photos per class and ten trials are classroom budgets, not proof for real use.
- One failed scene does not prove overfitting.
