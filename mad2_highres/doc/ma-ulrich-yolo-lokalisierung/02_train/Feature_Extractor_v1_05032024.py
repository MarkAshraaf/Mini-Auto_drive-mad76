from torchvision import datasets, transforms, models
import os , torch, time, copy, torchvision
import torch.nn as nn 
import torch.optim as optim
from torch.optim import lr_scheduler
import torch.backends.cudnn as cudnn
import matplotlib.pyplot as plt
import cv2 
import numpy as np

data_tranksforms = {
                    
                    'train' :   transforms.Compose([
                                                    transforms.RandomHorizontalFlip(),
                                                    transforms.Resize(256),
                                                    transforms.CenterCrop(224),
                                                    transforms.ToTensor(),
                                                    #transforms.Normalize()
                                                  ]),
                    'val' :     transforms.Compose([
                                                    transforms.RandomHorizontalFlip(),
                                                    transforms.Resize(256),
                                                    transforms.CenterCrop(224),
                                                    transforms.ToTensor(),
                                                    #transforms.Normalize()
                                                    ]),

                    'test' :     transforms.Compose([
                                                    transforms.RandomHorizontalFlip(),
                                                    transforms.Resize(256),
                                                    transforms.CenterCrop(224),
                                                    transforms.ToTensor(),
                                                    #transforms.Normalize()
                                                    ])                   
                    }

data_dir = "/home/labor/src/05_development/mad2_obb_reid/dummy"

image_dataset = {x : datasets.ImageFolder(os.path.join(data_dir, x), data_tranksforms[x]) for x in ['train','val', 'test']}

dataloaders = { x : torch.utils.data.DataLoader(image_dataset[x], batch_size=20,  shuffle=True,  num_workers=8) for x in ['train','val', 'test']}

dataset_size = {x :len(image_dataset) for x in ['train','val', 'test']}

class_name = image_dataset["train"].classes

device = torch.device("cuda:0" if torch.cuda.is_available() else "cpu")
print(device)

def train_model (model, criterion, optimizer, scheduler, num_epochs = 25):
    since = time.time()

    best_model_wts = copy.deepcopy(model.state_dict())
    best_acc =0.0

    for epoch in range(num_epochs):
        print(f'Epoch {epoch} / {num_epochs-1}')
        print("-"*10)

        for phase in ['train','val']:
            if phase == "train":
                model.train()
            else:
                model.eval()

            runnig_loss = 0.0
            runnig_corrects = 0

            for inputs, labels in dataloaders[phase]:
                inputs = inputs.to(device)
                labels = labels.to(device)

                optimizer.zero_grad()

                with torch.set_grad_enabled(phase== "train"):
                    outputs = model(inputs)
                    _, preds = torch.max(outputs,1)
                    loss = criterion(outputs,labels)

                    if phase == "train":
                        loss.backward()
                        optimizer.step()

                runnig_loss += loss.item() *inputs.size(0)
                runnig_corrects += torch.sum(preds == labels.data)

            if phase == "train":
                scheduler.step()
            
            epoch_loss = runnig_loss / dataset_size[phase]
            epoch_acc = runnig_corrects.double() / dataset_size[phase]

            print( f"{phase} loss : {epoch_loss:.4f} Acc: {epoch_acc:.4f}")

            if phase == "val":
                best_acc = epoch_acc
                best_model_wts = copy.deepcopy(model.state_dict())

        print()

    time_elapsed = time.time() - since

    print(f"Training complete in {time_elapsed // 60:.0f} m {time_elapsed % 60:0f}s")
    print(f"Best val Acc: {best_acc:4f}")

    model.load_state_dict(best_model_wts)
    return model


model_conv = models.resnet50(pretrained=True)
for param in model_conv.parameters():
    param.requires_grad =False

num_ftrs = model_conv.fc.in_features
model_conv.fc = nn.Linear(num_ftrs, len(class_name))

model_conv = model_conv.to(device=device)

criterion = nn.CrossEntropyLoss()

optimizer_conv = optim.SGD(model_conv.fc.parameters(), lr=0.001, momentum=0.9)

exp_lr_scheduler = lr_scheduler.StepLR(optimizer_conv,step_size=7,gamma=0.1)

model_conv = train_model(   model = model_conv,
                            criterion = criterion,
                            optimizer = optimizer_conv,
                            scheduler = exp_lr_scheduler,
                            num_epochs = 300
                        )


torch.save(model_conv.state_dict(), "mode49_feature_extractor_weights.pth")
torch.save(model_conv.state_dict(), "model49_feature_extractor_weights.pt")


def visual_mod (model, num_image= 17):
    was_training = model.training
    model.eval()
    image_so_far = 0

    fig = plt.figure()

    with torch.no_grad():
        for i, (inputs, labels) in enumerate(dataloaders["test"]):
            inputs = inputs.to(device)
            labels = labels.to(device)

            outputs = model(inputs)
            _, preds = torch.max(outputs,1)

            for j in range (inputs.size()[0]):
                image_so_far+=1
                ax = plt.subplot(num_image//2, 2, image_so_far)
                ax.axis("off")
                ax.set_title(f" predicted: {class_name[preds[j]]}")
                print(f" predicted: {class_name[preds[j]]}")

                img = np.transpose(inputs.cpu().data[j],(1,2,0))

                plt.imshow(img)
                plt.show()
                #cv2.imshow("ROS2 Image", img)
                #cv2.waitKey(1)


                if image_so_far == num_image:
                    model.train(mode=was_training)
                    return
        model.train(mode=was_training)


visual_mod(model_conv)
plt.show()
print("DONE")